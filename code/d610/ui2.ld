ENTRY(_start)
SECTIONS {
  . = 0x90100000;
  .text : { KEEP(*(.start)) *(.text .text.*) *(.rodata .rodata.*) *(.eh_frame) . = ALIGN(4); data_from = .; }
  .data : { data_at = .; *(.data .data.*) . = ALIGN(4); data_end = .; }
  .bss : { *(.bss .bss.* COMMON) . = ALIGN(16); mod_end = .; }
  work_end = 0x90100000 + 0xA00000;
}
