/* Linker script for STM32F103 */ 
/* Sample linker script for STM32F103 */
MEMORY
{
  FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 64K
  RAM (xrw)  : ORIGIN = 0x20000000, LENGTH = 20K
}

/* Sections etc. */
ENTRY(Reset_Handler)
SECTIONS
{
  .text : { *(.text) } > FLASH
  .data : { *(.data) } > RAM AT> FLASH
  .bss : { *(.bss) } > RAM
}