ENTRY(reset_handler)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x20004000, LENGTH = 0x4000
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