IOP_BIN = smb2man.irx
IOP_OBJS = smb2man.o smb2_fio.o imports.o
IOP_CFLAGS += -DSMB2_DRIVER -I. -I./smb2
IOP_INCS += -I../../../common

include $(PS2SDK)/Defs.make
include ../../../Rules.bin.make
include $(PS2SDK)/samples/Makefile.iopglobal