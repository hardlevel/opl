#!/bin/bash
cd /mnt/c/Users/Administrador/Documents/projetos/Open-PS2-Loader
export PS2DEV=/usr/local/ps2dev
export PS2SDK=/usr/local/ps2dev/ps2sdk
export GSKIT=/usr/local/ps2dev/gsKit
export PATH=/usr/local/ps2dev/ps2sdk/bin:/usr/local/ps2dev/bin:/usr/local/ps2dev/ee/bin:/usr/local/ps2dev/iop/bin:/usr/local/ps2dev/dvp/bin:$PATH
make clean
make