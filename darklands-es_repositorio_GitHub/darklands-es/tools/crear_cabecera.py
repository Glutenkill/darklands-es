#!/usr/bin/env python3
"""Convierte parche/patch.bin en src/patchdata.h (para compilar el instalador)."""
d=open('parche/patch.bin','rb').read()
with open('src/patchdata.h','w') as f:
    f.write('static const unsigned char PATCH[]={\n')
    for i in range(0,len(d),32):f.write(','.join(str(b) for b in d[i:i+32])+',\n')
    f.write('};\nstatic const unsigned long PATCH_LEN=%d;\n'%len(d))
