# Server helpers (package `nura-dipper-tools`)

For a Mi 8 that stays plugged in as a server. Each helper can be switched on or off; the choice survives a
restart:

```sh
dipper-feature list
sudo dipper-feature charge-limit off
```

| Feature | Default | What it does |
|---|---|---|
| `charge-limit` | on | Keeps the battery between 60 and 80 % (`/etc/dipper-charge-limit.conf`) |
| `low-battery` | on | Clean shutdown at 7 % when not charging (an abrupt power loss can damage the storage) |
| `screen-off` | on | Screen off after 5 idle minutes (`/etc/dipper-screen.conf`) |
| `power-key` | on | The power key controls the screen; a short press never shuts down |
| `status-line` | on | Status line on the tty console |
| `wifi-address` | on | The same Wi-Fi MAC after every start (in `device-xiaomi-dipper`) |
| `freeze-restart` | on | Hardware watchdog: restart when systemd hangs for 30 s |
| `crash-log` | off | Kernel messages to the PC over USB with netconsole (`nc -klu 6666` on the PC) |
| `usb-internet` | off | Internet from the PC over the USB cable when Wi-Fi is down |

## Internet over USB

The phone keeps `172.16.42.1` and adds `10.42.0.2`, the address a NetworkManager "Shared to other computers"
connection on the PC (`10.42.0.1`) hands out. The USB route has metric 700, so Wi-Fi (600) wins while it is
connected. DNS goes through the PC only while Wi-Fi is down.
