APPLICATION = tpf_telosb_diagnostico
BOARD ?= telosb
RIOTBASE ?= $(HOME)/RIOT
DEVELHELP ?= 1

USEMODULE += shell
USEMODULE += ztimer_msec

NODE_ID ?= 1
CFLAGS += -DNODE_ID=$(NODE_ID)
CFLAGS += -DSTDIO_UART_BAUDRATE=19200

include $(RIOTBASE)/Makefile.include
