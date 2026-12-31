SECTIONS {
	. = 0x400000;
	_base = .;
	.all : SUBALIGN(1) { *(.header) *(.text*) *(.rodata*) *(.data*) }
	_file_size = . - _base;
	.bss : { *(.bss*) *(COMMON) }
	_mem_size = . - _base;
	/DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
