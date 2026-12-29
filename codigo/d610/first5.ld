SECTIONS { . = 0xDF81A580; .text : { KEEP(*(.start)) *(.text*) *(.rodata*) *(.data*) *(.bss*) *(COMMON) . = ALIGN(4); } }
