# Screen console (branch `nura-dipper-console`)

For a Mi 8 without a desktop, for example a server: a full-screen terminal with a status line and an
on-screen keyboard, usable with one hand. Packages `nura-dipper-console` and `nura-dipper-tools`.

```sh
sudo apk add nura-dipper-console        # or: pmbootstrap install --add nura-dipper-console
sudo systemctl enable --now dipper-wl   # enabled by default on install
```

It asks for the password of `user` on the screen, then opens a tmux session.

## Keys

| Key | Action |
|---|---|
| Power | Screen off → dark → medium → light → off. Only the power key wakes the screen; touch does nothing while it is off |
| Volume Up | Show or hide the on-screen keyboard (full screen for `less`, `vim`, logs) |
| Volume Down | Esc |
| Swipe on the terminal | Scroll back (tmux copy mode; `q` or Esc leaves it) |
| Long press on a key | The second character shown in the key's corner (the key turns blue) |

The screen turns off after `IDLE_MINUTES` (5) without use. Brightness levels and the idle time are in
`/etc/dipper-screen.conf`: `BRIGHT_DARK=80 BRIGHT_MEDIUM=300 BRIGHT_LIGHT=1023` (0-1023).

## Status line

At the top: `󱐋 󰂁 73 󰤨 HomeWiFi 192.168.1.20 󰕓    2026-12-19 14:05`

- Bolt: green charging, blue cable plugged in but not charging, grey unplugged.
- Battery icon in 10 % steps, red up to 25 %, orange up to 50, blue up to 75, green above.
- Wi-Fi icon shows the signal; grey not connected, white connected, green with name and address when it
  carries the traffic. The USB icon works the same for the cable network.

The phone does not notice pulling the USB cable by itself; the status line shows it 10-15 s later, when the
PC stops answering (see [quirks.md](quirks.md)).

## On-screen keyboard

[wvkbd](https://git.sr.ht/~proycon/wvkbd) with patches in `temp/wvkbd`: a 7-row terminal layout (Esc, Tab, Ctrl,
F-keys, arrows, `^C`-style shortcuts), colours per key group, gaps and round corners, long press for a second
character, a round pop-up above the pressed key, a short buzz for every typed key.

```sh
dipper-keyboard                       # current settings
sudo dipper-keyboard 36 2             # height 36 % of the screen, 2 px gap
sudo dipper-keyboard top-font 65      # top row font size in % of the others (also bottom-font)
sudo dipper-keyboard color enter 2980b9      # colour of a key or group; dipper-keyboard colors lists them
sudo dipper-keyboard vibrate 30 25    # buzz strength in %, length in ms; vibrate off / vibrate on
sudo dipper-keyboard reset
```

The keyboard height is rounded so that a whole number of terminal lines fits above it.

The buzz needs kernel r106 or newer (vibration motor in the device tree). wvkbd prints every typed key (`-o`)
into `dipper-buzz`, which plays a short effect on `/dev/input/vibrator`. Shift, Ctrl, Alt, the layout keys and
Ctrl combinations stay silent: wvkbd does not print them. `dipper-buzz -1` buzzes once, for scripts and alerts
(`-s` strength in %, `-t` length in ms).

## Files

- `/etc/dipper-wl/`: `sway.conf`, `foot.ini` (JetBrains Mono Light 11, Noto Color Emoji, Symbols Nerd Font),
  `tmux.conf`, `status`, `screen`, `idle`, `keyboard`, `keyboard-colors.conf`, `terminal-loop`.
- `dipper-wl.service`: sway on tty7 as `user`.
- `/usr/lib/udev/rules.d/90-dipper-backlight.rules`: brightness writable for the `wheel` group.
- `/usr/lib/udev/rules.d/90-dipper-vibrator.rules`: the vibration motor as `/dev/input/vibrator` for the `wheel` group.

## The tty console (fallback)

`sudo systemctl disable --now dipper-wl` switches back to the text console on tty1: buffyboard keyboard
(`buffybox` patches in `main/buffybox`: extra rows, key colours, height, redraw fix), tmux status line
(`dipper-status`), screen off with `dipper-screen`. Keyboard: `dipper-tty-keyboard`.
