ENTRY(_start)
SECTIONS {
  . = 0xd0100000;
  .text : { KEEP(*(.start)) *(.text .text.*) *(.rodata .rodata.*) *(.eh_frame) . = ALIGN(4); data_from = .; }
  .data : { data_at = .; *(.data .data.*) . = ALIGN(4); data_end = .; }
  .bss : { *(.bss .bss.* COMMON) . = ALIGN(16); mod_end = .; }
  work_end = 0xd0100000 + 0xA00000;
}
