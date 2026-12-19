# Coloured prompt: green user@host (red for root), blue directory.
if [ -n "$BASH_VERSION" ] || [ -n "$BB_ASH_VERSION" ]; then
	case ${TERM:-dumb} in
	dumb) ;;
	*)
		if [ "$(id -u)" = 0 ]; then _c='1;31'; else _c='1;32'; fi
		PS1="\[\033[${_c}m\]\u@\h\[\033[0m\]:\[\033[1;34m\]\w\[\033[0m\]\\\$ "
		unset _c ;;
	esac
fi
