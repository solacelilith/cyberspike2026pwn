ENTRY(_start)
SECTIONS {
    /* RAM starts at 0x40000000 but QEMU places the DTB there */
    . = 0x40000000;
    
    /* 1 MiB for the DTB */
    . += 0x100000;
    .startup . : { boot.o(.text) }
    .text : { *(.text) }
    .data : { *(.data) }
    .bss : { *(.bss COMMON) }
    . = ALIGN(8);

    /* 4 kiB of stack memory */
    . += 0x1000;
    stack_top = .;
}
