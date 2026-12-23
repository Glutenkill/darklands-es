# Darklands en español (España)

Traducción de aficionados del clásico **Darklands** (MicroProse, 1992) al **español de España**.

**Traducción: Glutenkill**

- Textos del juego (historias, eventos, ciudades, santos, fórmulas, enemigos, objetos…)
- Interfaz y menús, fuentes con tildes y ñ
- Pantalla de inicio, Salón de la Fama y botones traducidos
- Los nombres de lugares y personas se mantienen en alemán histórico

> **Este repositorio NO contiene archivos del juego.** Hace falta tener tu propia copia
> legal de Darklands. El instalador solo aplica unas diferencias (un parche) sobre tus
> archivos originales y, antes, guarda una copia de seguridad.

## Cómo instalarlo

1. Necesitas el juego **original en inglés, sin modificar** (versión DOS, la misma que usa el parche).
2. Ve a la sección **Releases** de este repositorio y descarga el instalador de tu sistema:
   - Windows: `Instalar_Darklands_ES.exe`
   - Mac: `instalar_mac_arm64` (Apple Silicon) o `instalar_mac_intel`
   - Linux: `instalar_linux64`
3. Ejecútalo y escribe la ruta de la carpeta del juego (la que contiene `DARKLAND.EXE`),
   o arrastra la carpeta encima del instalador.
4. El instalador comprueba que los archivos son los originales, guarda una copia en
   `COPIA_ORIGINAL_EN_INGLES` y aplica la traducción. Si algo no coincide, **no toca nada**.
5. Para ver todo el texto nuevo, empieza una partida nueva.

Para volver al inglés: copia el contenido de `COPIA_ORIGINAL_EN_INGLES` sobre la carpeta del juego.

> Windows puede mostrar un aviso de SmartScreen porque el programa no está firmado.
> El código fuente está en `src/instalar.c` para que puedas revisarlo o compilarlo tú mismo.

## Estado

- Texto del juego: traducido (más del 96 %; el resto son tarjetas idénticas en ambos idiomas).
- Pueden quedar textos en inglés en las animaciones de intro y final.
- Algunas palabras sueltas del ejecutable no caben y están abreviadas (p. ej. «Oest»).
- Las mayúsculas con tilde no existen en la fuente del juego (se escriben sin tilde).

Si encuentras un error, abre un *Issue* indicando la pantalla y el texto.

## Compilar el instalador

```
python3 tools/crear_cabecera.py        # genera src/patchdata.h desde parche/patch.bin
gcc -O2 -o instalar src/instalar.c     # Linux/Mac
```
Para Windows desde otro sistema se puede usar `zig cc -target x86_64-windows-gnu`.

## Cómo se genera el parche

`tools/crear_parche.py ORIGINALES TRADUCIDOS parche/patch.bin` compara las dos carpetas y guarda
solo las diferencias (y las huellas SHA-256 para verificar). Los originales no se incluyen.

## Aviso legal

Proyecto de aficionados sin ánimo de lucro, sin relación con los titulares de Darklands.
No se distribuye el juego ni ninguno de sus archivos originales.
Licencia del código del instalador y las herramientas: MIT (ver `LICENSE`).
