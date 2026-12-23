#!/usr/bin/env python3
"""Genera parche/patch.bin comparando una carpeta con los ORIGINALES (en ingles)
y otra con los archivos TRADUCIDOS.  Uso:
    python3 crear_parche.py CARPETA_ORIGINALES CARPETA_TRADUCIDOS parche/patch.bin
Los originales NO se guardan en el parche: solo las diferencias."""
import struct,hashlib,sys
FILES=['FONTS.FNT','FONTS.UTL','DARKLAND.EXE','DARKLAND.LST','DARKLAND.SNT','DARKLAND.ALC','DARKLAND.DSC','DARKLAND.ENM','DARKLAND.LOC','BANNER.DAT','MSGFILES','DARKLAND.CTY']+['PICS/%s.PIC'%p for p in ['STARTSCR','BUTTON1','BUTTON2','BUTTON3','BUTTON4','HALLFAME','CHARGEN']]
def diff(a,b,gap=8):
    recs=[];n=min(len(a),len(b));i=0
    while i<n:
        if a[i]==b[i]:i+=1;continue
        s=i;last=i
        while i<n and i-last<=gap:
            if a[i]!=b[i]:last=i
            i+=1
        recs.append((s,b[s:last+1]));i=last+1
    if len(b)>len(a):recs.append((len(a),b[len(a):]))
    return recs
o,n,out=sys.argv[1:4]
blob=bytearray(b'DKES'+struct.pack('<I',len(FILES)))
for f in FILES:
    a=open(o+'/'+f,'rb').read();b=open(n+'/'+f,'rb').read();r=diff(a,b)
    blob+=f.encode().ljust(32,b'\0')+hashlib.sha256(a).digest()+hashlib.sha256(b).digest()+struct.pack('<III',len(a),len(b),len(r))
    for off,d in r:blob+=struct.pack('<II',off,len(d))+d
open(out,'wb').write(blob);print('parche creado:',len(blob),'bytes')
