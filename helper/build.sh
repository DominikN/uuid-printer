#!/bin/bash

CPU="cortex-m4"
# CPU="cortex-m0"

arm-none-eabi-gcc \
  -mcpu=${CPU} \
  -mthumb -Os \
  -ffreestanding -fno-builtin \
  -nostdlib -nostartfiles \
  -Wl,-T,uid_uart_sram.ld \
  -Wl,-Map,uid_uart_sram.map \
  -o uid_uart_sram.elf uid_uart_sram.c

arm-none-eabi-objcopy -O binary uid_uart_sram.elf uid_uart_sram.bin
arm-none-eabi-nm -n uid_uart_sram.elf

cp ./*.bin /build/