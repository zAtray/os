savedcmd_ep1.ko := ld -r -m elf_x86_64 -z noexecstack --no-warn-rwx-segments --build-id=sha1  -T /usr/lib/modules/7.0.10-arch1-1/build/scripts/module.lds -o ep1.ko ep1.o ep1.mod.o .module-common.o
