/* SPDX-License-Identifier: MIT
 * dipper-buzz: short vibration of the Mi 8's motor.
 *   ... | dipper-buzz [-e DEVICE] [-s PERCENT] [-t MS]   one buzz per character read (keyboard feedback)
 *   dipper-buzz -1 [-e DEVICE] [-s PERCENT] [-t MS]      one buzz, then exit (scripts, alerts)
 * The kernel ends each buzz after MS milliseconds, so reading never waits for the motor.
 */
#include <fcntl.h>
#include <linux/input.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char **argv)
{
	const char *dev = "/dev/input/vibrator";
	int percent = 30, ms = 25, once = 0, c;

	while ((c = getopt(argc, argv, "e:s:t:1")) != -1) {
		switch (c) {
		case 'e': dev = optarg; break;
		case 's': percent = atoi(optarg); break;
		case 't': ms = atoi(optarg); break;
		case '1': once = 1; break;
		default:
			fprintf(stderr, "usage: %s [-1] [-e device] [-s percent] [-t ms]\n", argv[0]);
			return 2;
		}
	}
	if (percent < 1 || percent > 100 || ms < 1 || ms > 2000) {
		fprintf(stderr, "dipper-buzz: strength 1-100 %%, length 1-2000 ms\n");
		return 2;
	}

	struct ff_effect effect = {
		.type = FF_RUMBLE,
		.id = -1,
		.replay.length = ms,
	};
	int fd = open(dev, O_RDWR | O_CLOEXEC);
	char name[64] = "";

	/*
	 * Kernel 7.1 driver ("spmi_haptics") reads the high byte of the
	 * magnitude as a percentage; the 7.3+ driver ("pmi8998_haptics")
	 * scales the motor voltage linearly over 0-65535.
	 */
	if (fd >= 0)
		ioctl(fd, EVIOCGNAME(sizeof name - 1), name);
	if (strcmp(name, "spmi_haptics") == 0)
		effect.u.rumble.strong_magnitude = percent << 8;
	else
		effect.u.rumble.strong_magnitude = percent * 0xffff / 100;

	if (fd < 0 || ioctl(fd, EVIOCSFF, &effect) < 0) {
		perror(dev);
		if (!once)
			while (getchar() != EOF)
				; /* keep draining, so the keyboard never blocks on a full pipe */
		return 1;
	}
	struct input_event play = { .type = EV_FF, .code = effect.id, .value = 1 };

	if (once) {
		if (write(fd, &play, sizeof play) < 0)
			return 1;
		/* The effect is removed when the device is closed: stay until it has played */
		struct timespec t = { ms / 1000, (ms % 1000 + 10) * 1000000L };
		nanosleep(&t, NULL);
		return 0;
	}
	while ((c = getchar()) != EOF) {
		if ((c & 0xc0) == 0x80)
			continue; /* UTF-8 continuation byte: still the same key */
		if (write(fd, &play, sizeof play) < 0)
			perror(dev);
	}
	return 0;
}
