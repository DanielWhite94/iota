all:
	gcc iota.c -o iota -Wall -O3
$(OBJS):

# Strip comments and any whitespace which is not needed.
iota.min.c: iota.c
	@gcc -fpreprocessed -dD -P -E iota.c | perl -0pe 's/("(?:\\.|[^"\\])*"|\x27(?:\\.|[^\x27\\])*\x27|^#.*\n)|((?<=\w)\s+(?=\w)|(?<=\+)\s+(?=\+)|(?<=-)\s+(?=-)|(?<=&)\s+(?=&))|\s+/$$1 || ($$2 ? " " : "")/gem' > $@

size: iota.min.c
	@wc -c < iota.min.c

# Make a QR code holding iota as an executable (see README.md).
qr:
	@$(MAKE) --no-print-directory -C qr

.PHONY: all size qr
