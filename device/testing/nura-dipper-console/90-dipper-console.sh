# Start the status line session after a login on the phone's own screen.
# Not for SSH, root or nested shells. Delete /etc/dipper-console/autostart to turn it off.
if [ -f /etc/dipper-console/autostart ] && [ -z "$TMUX" ] && [ -z "$SSH_CONNECTION" ] && [ "$(id -u)" != 0 ]; then
	case $- in
		*i*) [ "$(tty 2>/dev/null)" = /dev/tty1 ] && dipper-console ;;
	esac
fi
