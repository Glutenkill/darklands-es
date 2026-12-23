/* Instalador del parche de traduccion de Darklands al espanol (Espana).
   No contiene ningun archivo original del juego: solo diferencias (parche)
   que se aplican sobre TUS archivos originales. Licencia: MIT. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#ifdef _WIN32
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#include <sys/stat.h>
#define MKDIR(p) mkdir(p,0755)
#endif
#include "patchdata.h"

/* ---------- SHA-256 ---------- */
typedef struct{uint32_t s[8];uint64_t n;uint8_t b[64];size_t l;}SHA;
static const uint32_t K[64]={0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
#define ROR(x,n) (((x)>>(n))|((x)<<(32-(n))))
static void blk(SHA*c,const uint8_t*p){uint32_t w[64],a,b,cc,d,e,f,g,h,t1,t2;int i;
 for(i=0;i<16;i++)w[i]=(uint32_t)p[i*4]<<24|p[i*4+1]<<16|p[i*4+2]<<8|p[i*4+3];
 for(i=16;i<64;i++){uint32_t s0=ROR(w[i-15],7)^ROR(w[i-15],18)^(w[i-15]>>3),s1=ROR(w[i-2],17)^ROR(w[i-2],19)^(w[i-2]>>10);w[i]=w[i-16]+s0+w[i-7]+s1;}
 a=c->s[0];b=c->s[1];cc=c->s[2];d=c->s[3];e=c->s[4];f=c->s[5];g=c->s[6];h=c->s[7];
 for(i=0;i<64;i++){t1=h+(ROR(e,6)^ROR(e,11)^ROR(e,25))+((e&f)^(~e&g))+K[i]+w[i];t2=(ROR(a,2)^ROR(a,13)^ROR(a,22))+((a&b)^(a&cc)^(b&cc));h=g;g=f;f=e;e=d+t1;d=cc;cc=b;b=a;a=t1+t2;}
 c->s[0]+=a;c->s[1]+=b;c->s[2]+=cc;c->s[3]+=d;c->s[4]+=e;c->s[5]+=f;c->s[6]+=g;c->s[7]+=h;}
static void sha_init(SHA*c){static const uint32_t i[8]={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};memcpy(c->s,i,32);c->n=0;c->l=0;}
static void sha_up(SHA*c,const uint8_t*p,size_t n){c->n+=n;while(n){size_t k=64-c->l;if(k>n)k=n;memcpy(c->b+c->l,p,k);c->l+=k;p+=k;n-=k;if(c->l==64){blk(c,c->b);c->l=0;}}}
static void sha_fin(SHA*c,uint8_t*o){uint64_t bits=c->n*8;uint8_t z=0x80;sha_up(c,&z,1);z=0;while(c->l!=56)sha_up(c,&z,1);uint8_t L[8];int i;for(i=0;i<8;i++)L[i]=(uint8_t)(bits>>(56-8*i));sha_up(c,L,8);for(i=0;i<8;i++){o[i*4]=c->s[i]>>24;o[i*4+1]=c->s[i]>>16;o[i*4+2]=c->s[i]>>8;o[i*4+3]=c->s[i];}}
static void sha_buf(const uint8_t*p,size_t n,uint8_t*o){SHA c;sha_init(&c);sha_up(&c,p,n);sha_fin(&c,o);}

/* ---------- utilidades ---------- */
static uint8_t* readf(const char*path,size_t*n){FILE*f=fopen(path,"rb");if(!f)return NULL;fseek(f,0,SEEK_END);long l=ftell(f);fseek(f,0,SEEK_SET);uint8_t*b=malloc(l?l:1);if(fread(b,1,l,f)!=(size_t)l){fclose(f);free(b);return NULL;}fclose(f);*n=l;return b;}
static int writef(const char*path,const uint8_t*b,size_t n){FILE*f=fopen(path,"wb");if(!f)return 0;int ok=fwrite(b,1,n,f)==n;ok&=fclose(f)==0;return ok;}
static uint32_t u32(const uint8_t*p){return p[0]|p[1]<<8|p[2]<<16|(uint32_t)p[3]<<24;}
typedef struct{char name[33];const uint8_t*so,*sn;uint32_t so_n,sn_n,nrec;const uint8_t*recs;}ENT;
static ENT ents[64];static int nent;
static void pause_exit(int code){printf("\nPulsa ENTER para salir...");fflush(stdout);getchar();exit(code);}
static void parse(void){const uint8_t*p=PATCH;if(memcmp(p,"DKES",4)){printf("Parche corrupto.\n");pause_exit(2);}nent=u32(p+4);p+=8;
 for(int i=0;i<nent;i++){ENT*e=&ents[i];memcpy(e->name,p,32);e->name[32]=0;p+=32;e->so=p;p+=32;e->sn=p;p+=32;e->so_n=u32(p);e->sn_n=u32(p+4);e->nrec=u32(p+8);p+=12;e->recs=p;
  for(uint32_t r=0;r<e->nrec;r++){uint32_t l=u32(p+4);p+=8+l;}}}
static uint8_t* apply(ENT*e,const uint8_t*base){uint8_t*o=calloc(e->sn_n?e->sn_n:1,1);size_t m=e->so_n<e->sn_n?e->so_n:e->sn_n;memcpy(o,base,m);
 const uint8_t*p=e->recs;for(uint32_t r=0;r<e->nrec;r++){uint32_t off=u32(p),l=u32(p+4);p+=8;if((uint64_t)off+l>e->sn_n){free(o);return NULL;}memcpy(o+off,p,l);p+=l;}return o;}
static int same(const uint8_t*a,const uint8_t*b){return memcmp(a,b,32)==0;}
static void mkdirs(const char*root,const char*rel){char t[1200];snprintf(t,sizeof t,"%s",root);MKDIR(t);const char*s=rel;char*q;char sub[1200];snprintf(sub,sizeof sub,"%s/%s",root,rel);q=strrchr(sub,'/');if(q){*q=0;MKDIR(sub);}(void)s;}

int main(int argc,char**argv){
 char dir[1100];
 printf("=====================================================\n  DARKLANDS EN ESPANOL (ESPANA) - INSTALADOR DEL PARCHE\n=====================================================\n\n");
 printf("Este programa NO contiene archivos del juego: solo aplica la\ntraduccion sobre TUS archivos originales, guardando antes una copia.\n\n");
 parse();
 if(argc>1){snprintf(dir,sizeof dir,"%s",argv[1]);}
 else{FILE*t=fopen("DARKLAND.EXE","rb");if(t){fclose(t);strcpy(dir,".");printf("Usando la carpeta actual.\n");}
  else{printf("Escribe la ruta de la carpeta de Darklands (la que contiene DARKLAND.EXE),\nejemplo: C:\\JUEGOS\\DARKLAND\nTambien puedes arrastrar la carpeta encima de este programa.\n\nRuta: ");fflush(stdout);
   if(!fgets(dir,sizeof dir,stdin))return 1;}}
 size_t L=strlen(dir);while(L&&(dir[L-1]=='\n'||dir[L-1]=='\r'||dir[L-1]=='"'||dir[L-1]==' '||dir[L-1]=='\\'||dir[L-1]=='/'))dir[--L]=0;
 if(dir[0]=='"'){memmove(dir,dir+1,strlen(dir));}
 char exe[1300];snprintf(exe,sizeof exe,"%s/DARKLAND.EXE",dir);FILE*t=fopen(exe,"rb");
 if(!t){printf("\nERROR: no encuentro DARKLAND.EXE en \"%s\".\n",dir);pause_exit(1);}fclose(t);
 char bak[1300];snprintf(bak,sizeof bak,"%s/COPIA_ORIGINAL_EN_INGLES",dir);
 /* 1) comprobar todo antes de escribir nada */
 uint8_t*newb[64];uint8_t*basep[64];int action[64];int bad=0;
 for(int i=0;i<nent;i++){ENT*e=&ents[i];char pg[1300],pb[1300];snprintf(pg,sizeof pg,"%s/%s",dir,e->name);snprintf(pb,sizeof pb,"%s/%s",bak,e->name);
  size_t n;uint8_t h[32];uint8_t*g=readf(pg,&n);newb[i]=NULL;basep[i]=NULL;action[i]=0;
  if(!g){printf("  FALTA   %s\n",e->name);bad++;continue;}
  sha_buf(g,n,h);
  if(same(h,e->so)){action[i]=1;basep[i]=g;}
  else if(same(h,e->sn)){action[i]=2;free(g);printf("  ya traducido: %s\n",e->name);}
  else{free(g);size_t n2;uint8_t*b=readf(pb,&n2);if(b){sha_buf(b,n2,h);if(same(h,e->so)){action[i]=3;basep[i]=b;}else free(b);}
   if(!action[i]){printf("  DISTINTO %s (no es el original en ingles)\n",e->name);bad++;}}
  if(action[i]==1||action[i]==3){newb[i]=apply(e,basep[i]);uint8_t h2[32];if(!newb[i]){bad++;continue;}sha_buf(newb[i],e->sn_n,h2);if(!same(h2,e->sn)){printf("  ERROR interno al aplicar %s\n",e->name);bad++;}}}
 if(bad){printf("\nNo se ha modificado NADA.\nLos archivos de arriba no coinciden con la version original en ingles que\nespera el parche (o el juego ya tiene otro parche/traduccion instalado).\nSolucion: usa una carpeta con el juego original sin modificar.\n");pause_exit(1);}
 /* 2) copia de seguridad y escritura */
 MKDIR(bak);char pbd[1300];snprintf(pbd,sizeof pbd,"%s/PICS",bak);MKDIR(pbd);
 int done=0;
 for(int i=0;i<nent;i++){ENT*e=&ents[i];if(action[i]!=1&&action[i]!=3)continue;char pg[1300],pb[1300];snprintf(pg,sizeof pg,"%s/%s",dir,e->name);snprintf(pb,sizeof pb,"%s/%s",bak,e->name);
  if(action[i]==1){if(!writef(pb,basep[i],e->so_n)){printf("ERROR guardando copia de %s\n",e->name);pause_exit(1);}}
  if(!writef(pg,newb[i],e->sn_n)){printf("ERROR escribiendo %s (cierra el juego/DOSBox y reintenta)\n",e->name);pause_exit(1);}
  printf("  OK      %s\n",e->name);done++;}
 printf("\nLISTO: %d archivos traducidos.\nCopia de los originales en: %s\nPara volver al ingles, copia esa carpeta sobre la del juego.\nPara ver todo el texto nuevo, empieza una partida nueva.\n",done,bak);
 pause_exit(0);return 0;}
