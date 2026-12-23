# Cómo subir el proyecto a tu GitHub (sin saber de programación)

Necesitas una cuenta en https://github.com (gratuita). Todo se hace desde el navegador.

## Parte 1: crear el repositorio y subir los archivos

1. Entra en GitHub e inicia sesión.
2. Arriba a la derecha pulsa el botón **+** y elige **New repository**.
3. Rellena:
   - **Repository name:** `darklands-es` (o el nombre que quieras).
   - **Description:** `Traducción al español de España de Darklands`.
   - Marca **Public** (público) para que otros puedan descargarlo.
   - No marques nada más (ni README, ni .gitignore, ni licencia: ya los traigo yo).
4. Pulsa **Create repository**.
5. En la página nueva busca el enlace pequeño **uploading an existing file** y púlsalo.
6. En tu ordenador abre la carpeta `darklands-es` que viene en el zip.
   Selecciona **todo lo que hay dentro** (`README.md`, `LICENSE`, `.gitignore` y las carpetas
   `src`, `parche`, `tools`) y arrástralo a la ventana de GitHub.
   - **No arrastres la carpeta `dist`**: esos programas se suben en la parte 2.
   - Si no ves `.gitignore` es porque tu sistema oculta los archivos que empiezan por punto; no pasa nada si no lo subes.
7. Baja hasta el cuadro **Commit changes**, escribe `Primera versión` y pulsa el botón verde **Commit changes**.

## Parte 2: publicar los instaladores para descargar (Releases)

1. En la página de tu repositorio, a la derecha, pulsa **Releases** y luego **Create a new release**
   (si no lo ves: pestaña **Code** > a la derecha **Releases** > **Create a new release**).
2. En **Choose a tag** escribe `v1.0` y pulsa **Create new tag**.
3. **Release title:** `Darklands en español v1.0`.
4. En el cuadro de descripción escribe, por ejemplo: `Instalador de la traducción. Necesitas tu copia original del juego.`
5. Abajo, en el recuadro **Attach binaries**, arrastra los cuatro archivos de la carpeta `dist`:
   `Instalar_Darklands_ES.exe`, `instalar_mac_arm64`, `instalar_mac_intel` e `instalar_linux64`.
6. Pulsa **Publish release**.

Listo: cualquiera puede entrar en tu repositorio, ir a Releases y descargar el instalador.

## Importante (legal)

- No subas nunca archivos del juego (`DARKLAND.EXE`, `MSGFILES`, imágenes `.PIC`, etc.), ni originales ni traducidos.
  Solo lo que hay en este paquete, que son únicamente diferencias y el programa que las aplica.
- Tampoco subas los CSV de revisión editorial: contienen el texto original en inglés junto a la traducción.
- Si cambias de opinión sobre la licencia o el nombre, puedes editar `LICENSE` y `README.md` directamente en GitHub (icono del lápiz).

## Cuando haya una versión nueva

Repite la parte 1 pulsando **Add file > Upload files** en la página del repositorio
(sustituye `parche/patch.bin`) y crea una nueva release `v1.1` como en la parte 2.
