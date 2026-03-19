#!/usr/bin/env bash

set -u
set -o pipefail

# ── Colors & logging ───────────────────────────────────────────────────────────
CLR_ERR='\e[31m'; CLR_OK='\e[32m'; CLR_WARN='\e[33m'; CLR_INFO='\e[34m'; CLR_RST='\e[0m'

ts() { date '+%Y-%m-%d %H:%M:%S'; }
log()        { echo -e "[$(ts)] $*"; }
log_info()   { echo -e "[$(ts)] ${CLR_INFO}$*${CLR_RST}"; }
log_ok()     { echo -e "[$(ts)] ${CLR_OK}$*${CLR_RST}"; }
log_warn()   { echo -e "[$(ts)] ${CLR_WARN}$*${CLR_RST}"; }
log_err()    { echo -e "[$(ts)] ${CLR_ERR}$*${CLR_RST}"; }

need() {
  command -v "$1" >/dev/null 2>&1 || { log_err "Missing dependency: $1"; exit 1; }
}

need stm32flash
need gpioset
need killall

# ROSbot 3
GPIOCHIP="gpiochip0"
GPIO_BOOT0=17
GPIO_RST=18
SERIAL_PORT="/dev/ttyAMA0"
RAM_START=0x20004000

# Panther
# GPIOCHIP="gpiochip0"
# GPIO_BOOT0=24
# GPIO_RST=22
# SERIAL_PORT="/dev/ttyAMA5"
# RAM_START=0x20001800

release_lines() {
  killall gpioset 2>/dev/null || true
  sleep 0.1
}

set_boot0() {
  release_lines
  gpioset -z -c ${GPIOCHIP} ${GPIO_BOOT0}=$1
}

set_rst() {
  release_lines
  gpioset -z -c ${GPIOCHIP} ${GPIO_RST}=$1
}

enter_bootloader() {
  set_boot0 1
  set_rst 1
  sleep 0.5
  set_rst 0
}

exit_bootloader() {
  set_boot0 0
  set_rst 1
  sleep 0.5
  set_rst 0
}

# ── Enter bootloader ────────────────────────────────────────────────────────────
log_info "Entering STM32 bootloader mode..."
enter_bootloader
sleep 0.1

# ── Flash firmware ──────────────────────────────────────────────────────────────
log_info "Flashing STM32 firmware..."
# 1) enter ROM bootloader with your GPIO script

stm32flash -b 57600 -m 8e1 -S ${RAM_START} -w build/uid_uart_sram.bin ${SERIAL_PORT}
stm32flash -b 57600 -m 8e1 -g ${RAM_START} ${SERIAL_PORT}

stty -F ${SERIAL_PORT} 57600 cs8 -parenb -cstopb raw -echo
timeout 3 cat ${SERIAL_PORT}


log_ok "Done."