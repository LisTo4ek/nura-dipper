// Screen control for the Mi 8 console: off after some idle minutes, and toggled by the power key.
// While the screen is off the touchscreen is grabbed, so the tap that wakes it types nothing.
// Usage: dipper-screen IDLE_SECONDS(0 = never) POWER_KEY(0|1)
#include <dirent.h>
#include <fcntl.h>
#include <linux/input.h>
#include <poll.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/inotify.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

#define MAXDEV 32
#define BLANK "/sys/class/graphics/fb0/blank"
#define DPMS "/sys/class/drm/card0-DSI-1/dpms"

struct dev { int fd; char node[32]; bool touch, power, grabbed, down; };
static struct dev devs[MAXDEV];
static int ndev;

static time_t now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec; }

static bool screen_on(void) {
	char b[8] = "";
	int fd = open(DPMS, O_RDONLY | O_CLOEXEC);
	if (fd < 0) return true;
	ssize_t n = read(fd, b, sizeof b - 1);
	close(fd);
	return n <= 0 || strncmp(b, "Off", 3) != 0;
}

// Grab the touchscreen only between touches, otherwise the keyboard never sees the finger lift.
static void update_grabs(bool on) {
	for (int i = 0; i < ndev; i++) {
		struct dev *d = &devs[i];
		if (!d->touch || d->grabbed == !on || d->down) continue;
		if (ioctl(d->fd, EVIOCGRAB, on ? 0 : 1) == 0) d->grabbed = !on;
	}
}

static void set_screen(bool on, const char *why) {
	int fd = open(BLANK, O_WRONLY | O_CLOEXEC);
	if (fd < 0 || write(fd, on ? "0" : "4", 1) != 1) perror(BLANK);
	if (fd >= 0) close(fd);
	printf("screen %s (%s)\n", on ? "on" : "off", why);
	update_grabs(on);
}

static void scan(bool power_key) {
	DIR *dir = opendir("/dev/input");
	if (!dir) return;
	for (struct dirent *e; (e = readdir(dir));) {
		if (strncmp(e->d_name, "event", 5) || strlen(e->d_name) >= sizeof devs[0].node) continue;
		bool known = false;
		for (int i = 0; i < ndev; i++) known |= !strcmp(devs[i].node, e->d_name);
		if (known || ndev == MAXDEV) continue;
		char path[300], name[128] = "";
		snprintf(path, sizeof path, "/dev/input/%s", e->d_name);
		int fd = open(path, O_RDONLY | O_NONBLOCK | O_CLOEXEC);
		if (fd < 0) continue;
		ioctl(fd, EVIOCGNAME(sizeof name - 1), name);
		struct dev d = { .fd = fd, .touch = !strcmp(name, "stmfts"), .power = !strcmp(name, "pm8941_pwrkey") };
		strcpy(d.node, e->d_name);
		if (d.power && power_key && ioctl(fd, EVIOCGRAB, 1)) perror("power key grab");
		devs[ndev++] = d;
	}
	closedir(dir);
}

int main(int argc, char **argv) {
	setvbuf(stdout, NULL, _IOLBF, 0);
	long idle = argc > 1 ? atol(argv[1]) : 300;
	bool power_key = argc > 2 ? atoi(argv[2]) : true;
	if (idle < 0) idle = 0;
	if (idle > 86400) idle = 86400;
	int in = inotify_init1(IN_NONBLOCK | IN_CLOEXEC);
	inotify_add_watch(in, "/dev/input", IN_CREATE | IN_ATTRIB);
	scan(power_key);
	printf("%d input devices, idle %ld s, power key %s\n", ndev, idle, power_key ? "on" : "off");
	time_t last = now();

	for (;;) {
		struct pollfd p[MAXDEV + 1] = { { .fd = in, .events = POLLIN } };
		for (int i = 0; i < ndev; i++) p[i + 1] = (struct pollfd){ .fd = devs[i].fd, .events = POLLIN };
		int wait = -1;
		if (idle && screen_on()) {
			time_t left = idle - (now() - last);
			wait = left > 0 ? (int)left * 1000 : 0;
		}
		int polled = ndev, r = poll(p, polled + 1, wait);
		if (r < 0) continue;
		if (r == 0) {
			if (screen_on()) set_screen(false, "idle");
			last = now();
			continue;
		}
		bool wake = false, toggle = false;
		for (int i = polled - 1; i >= 0; i--) {
			if (!p[i + 1].revents) continue;
			struct dev *d = &devs[i];
			struct input_event ev[64];
			ssize_t n = read(d->fd, ev, sizeof ev);
			if (n <= 0) {	// device is gone
				if (p[i + 1].revents & (POLLHUP | POLLERR)) { close(d->fd); devs[i] = devs[--ndev]; }
				continue;
			}
			for (size_t k = 0; k < n / sizeof *ev; k++) {
				if (ev[k].type != EV_KEY) continue;
				if (d->touch && ev[k].code == BTN_TOUCH) d->down = ev[k].value;
				last = now();
				if (!d->power) wake |= ev[k].value != 0;
				else if (power_key && ev[k].value == 1) toggle = true;
			}
		}
		if (p[0].revents) {
			char buf[4096];
			while (read(in, buf, sizeof buf) > 0) ;
			scan(power_key);
		}
		bool on = screen_on();
		if (toggle) set_screen(!on, "power key");
		else if (wake && !on) set_screen(true, "touch or key");
		else update_grabs(on);
	}
}
