savedcmd_1.mod := printf '%s\n'   1.o | awk '!x[$$0]++ { print("./"$$0) }' > 1.mod
