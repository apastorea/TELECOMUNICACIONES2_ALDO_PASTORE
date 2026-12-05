APPLICATION = tpf_telosb_diagnostico
BOARD ?= telosb
RIOTBASE ?= $(HOME)/RIOT
DEVELHELP ?= 1

USEMODULE += shell
USEMODULE += shell_cmds_default
USEMODULE += ztimer_msec

NODE_ID ?= 1
CFLAGS += -DNODE_ID=$(NODE_ID)

include $(RIOTBASE)/Makefile.include
