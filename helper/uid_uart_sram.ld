ENTRY(reset_handler)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x20001800, LENGTH = 0x2800
}

SECTIONS
{
    . = ORIGIN(RAM);

    .isr_vector :
    {
        KEEP(*(.isr_vector))
    } > RAM

    .text :
    {
        *(.text*)
        *(.rodata*)
    } > RAM

    .data :
    {
        *(.data*)
    } > RAM

    .bss :
    {
        *(.bss*)
        *(COMMON)
    } > RAM
}