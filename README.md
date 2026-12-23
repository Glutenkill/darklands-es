# Darklands en español

Traducción al español de España de **Darklands** (MicroProse, 1992), realizada por **Glutenkill**.

Este repositorio **no contiene ningún archivo original del juego**. Solo incluye un parche/instalador que modifica los archivos de *tu propia copia* de Darklands.

## Qué incluye la traducción

- Todos los textos del juego (archivos `MSGFILES`), traducidos por completo.
- Textos del ejecutable y de los archivos `DARKLAND.*`.
- Fuentes adaptadas para los caracteres del español.
- Teclas rápidas de los menús adaptadas al español.
- Nombres de lugares y personas mantenidos en alemán histórico, como en el juego original.
- Abreviatura "S." para "San" en los nombres de santos.

## Requisitos

- Una copia legítima de Darklands en inglés y **sin modificar** (por ejemplo, la edición de GOG o Steam).
- Windows, Mac o Linux para usar el instalador.

> Este proyecto no proporciona el juego ni enlaces para descargarlo de forma ilegal.

## Instalación

1. Descarga el instalador de tu sistema:

   | Sistema | Archivo |
   |---|---|
   | Windows | [`Instalar_Darklands_ES.exe`](dist/Instalar_Darklands_ES.exe) |
   | Mac con Apple Silicon | [`instalar_mac_arm64`](dist/instalar_mac_arm64) |
   | Mac con Intel | [`instalar_mac_intel`](dist/instalar_mac_intel) |
   | Linux | [`instalar_linux64`](dist/instalar_linux64) |

2. Ejecútalo y escribe la ruta de la carpeta del juego (la que contiene `DARKLAND.EXE`), o arrastra esa carpeta encima del instalador.
3. El instalador comprueba que los archivos son los originales, guarda una copia en `COPIA_ORIGINAL_EN_INGLES` y aplica la traducción. Si algo no coincide, no toca nada.
4. Empieza una partida nueva para ver todo el texto traducido.

Para volver al inglés, copia el contenido de `COPIA_ORIGINAL_EN_INGLES` sobre la carpeta del juego.

> Windows puede mostrar un aviso de SmartScreen porque el programa no está firmado. El código está en [`src/instalar.c`](src/instalar.c), por si quieres revisarlo o compilarlo.

## Estado

- Pueden quedar textos en inglés en las animaciones de intro y final.
- Algunas palabras del ejecutable no caben y están abreviadas (por ejemplo, «Oest»).
- Las mayúsculas van sin tilde, porque la fuente del juego no las tiene.

## Problemas conocidos

Si encuentras algún error de traducción, texto cortado o fallo al jugar, abre una *issue* indicando:

- Dónde ocurre (ciudad, menú, pantalla).
- Una captura de pantalla, si es posible.
- Tu versión del juego y cómo lo ejecutas.

## Compilar el instalador

```
python3 tools/crear_cabecera.py        # genera src/patchdata.h desde parche/patch.bin
gcc -O2 -o instalar src/instalar.c     # Linux y Mac
```

`tools/crear_parche.py` compara la carpeta original con la traducida y guarda solo las diferencias.

## Créditos

- Traducción y adaptación: **Glutenkill**
- Juego original: MicroProse / Arnold Hendrick y equipo de desarrollo.

## Licencia

El parche, las herramientas y los textos traducidos se publican bajo la licencia MIT (ver [LICENSE](LICENSE)).

**Darklands** es propiedad de sus respectivos titulares de derechos. Este es un proyecto de aficionados, sin ánimo de lucro y sin relación oficial con ellos. Este repositorio no distribuye código, gráficos, sonidos ni datos originales del juego.
