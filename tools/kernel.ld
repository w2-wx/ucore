OUTPUT_FORMAT("elf64-sw_64")
OUTPUT_ARCH(sw_64)
ENTRY(kern_entry)

BASE_ADDRESS = 0xffffffff80910000;

SECTIONS
{
    . = BASE_ADDRESS;

    .text : {
        *(.text .text.* .gnu.linkonce.t.*)
    }

    PROVIDE(etext = .);

    .rodata : {
        *(.rodata .rodata.* .gnu.linkonce.r.*)
    }

    . = ALIGN(0x2000);

    .data : {
        *(.data)
        *(.data.*)
    }

    .got : {
        *(.got)
    }

    .sdata : {
        *(.sdata)
        *(.sdata.*)
    }

    PROVIDE(edata = .);

    .bss : {
        *(.sbss*)
        *(.bss)
        *(.bss.*)
    }

    PROVIDE(end = .);

    /DISCARD/ : {
        *(.eh_frame .note.GNU-stack)
    }
}
