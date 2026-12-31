# Builds iota as a tiny executable, makes a QR code of it, then reads that back to check it.
# Needs qrencode and zbarimg (packages qrencode and zbar-tools).
FLAGS = -std=gnu89 -w -Oz -ffreestanding -fno-builtin -nostdlib -static -fno-pic -no-pie \
	-fno-stack-protector -fcf-protection=none -fno-asynchronous-unwind-tables -fno-ident \
	-mno-sse -fno-jump-tables -fno-tree-loop-distribute-patterns \
	-falign-functions=1 -falign-jumps=1 -falign-loops=1 -falign-labels=1 \
	-Wl,-T,link.ld -Wl,--build-id=none -Wl,-z,noexecstack -Wl,--no-warn-rwx-segments

iota.png: iota
	qrencode -8 -l L -s 6 -r iota -o $@
	zbarimg -q --raw -Sbinary $@ | cmp - iota
	@echo "$$(wc -c < iota) bytes, reads back the same"

iota: wrap.c header.S link.ld ../iota.c Makefile
	gcc $(FLAGS) wrap.c header.S -o iota.o
	objcopy -O binary iota.o $@
	chmod +x $@

.DELETE_ON_ERROR:
