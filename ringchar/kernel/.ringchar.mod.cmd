savedcmd_/home/nihil/ringchar/kernel/ringchar.mod := printf '%s\n'   ringchar.o | awk '!x[$$0]++ { print("/home/nihil/ringchar/kernel/"$$0) }' > /home/nihil/ringchar/kernel/ringchar.mod
