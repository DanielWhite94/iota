# The ELF header, for one segment that is readable, writable and executable. The program header starts 8 bytes
# before the end of the main one, as those are fields that Linux ignores or that agree.
.intel_syntax noprefix
.section .header, "a"
	.byte 0x7f, 'E', 'L', 'F', 2, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0
	.word 2, 62
	.long 1
	.quad _start, 56, 0
	.long 0
	.word 64, 56
	.long 1, 7
	.quad 0, _base, _base, _file_size, _mem_size, 4096
