# Atribuciones de recursos

## Codigo y librerias

Las dependencias se descargan desde el repositorio docente
[`angel-udit/third-party`](https://github.com/angel-udit/third-party) mediante
`libraries/download-libraries.py`.

Cada dependencia incluye su propio archivo de licencia dentro de la carpeta
generada por el script. El proyecto utiliza directamente SDL3, GLAD, GLM y
SOIL2.

El script de descarga indica que fue proporcionado por Angel Rodriguez para
UDIT y que se distribuye como dominio publico.

## Assets visuales

El historial original del repositorio no contiene URLs, autores ni licencias
para las siguientes imagenes. Las rutas de esta tabla son relativas a
`binaries/MyLandscape`:

| Recurso | Uso | Estado de atribucion |
| --- | --- | --- |
| `assets/heightmaps/heightmap.png` | Elevacion del terreno | Procedencia no registrada |
| `assets/textures/grand-canyon.jpg` | Textura del terreno | Procedencia no registrada |
| `assets/textures/vegetation/rock.png` | Billboard transparente | Procedencia no registrada |
| `assets/textures/vegetation/Rock-Texture-Surface.jpg` | Textura de la malla 3D | Procedencia no registrada |
| `assets/skybox/sky-cube-map-0.png` a `5.png` | Cubemap | Procedencia no registrada |

El archivo `assets/Rock1.obj` incluye una cabecera que indica que fue exportado
con Blender 2.67, pero no identifica autor, URL o licencia.

## Accion necesaria antes de publicar

La procedencia desconocida no debe presentarse como autoria propia. Antes de una
publicacion fuera del contexto academico se debe realizar una de estas acciones:

1. Recuperar las URLs y licencias originales y completar esta tabla
2. Sustituir los recursos por alternativas propias o con licencia conocida
3. Retirar los recursos cuya redistribucion no se pueda justificar

Los assets alternativos almacenados en `assets/skybox/legacy` tampoco incluyen
informacion de licencia en el repositorio.
