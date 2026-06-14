# Gran Canyon in OpenGL

Proyecto final de Programacion Grafica desarrollado en C++ y OpenGL 3.3. La
aplicacion genera un paisaje de canyon a partir de un mapa de alturas e integra
un grafo de escena, camara libre, mallas OBJ, elementos transparentes, skybox,
iluminacion dinamica y postprocesado.

Repositorio:
https://github.com/martinwthalex/Gran-Canyon-in-OpenGL

## Requisitos

- Windows 10 u 11
- Visual Studio 2022
- Componente `Desarrollo para el escritorio con C++`
- Python 3
- Conexion a Internet para descargar las librerias

## Preparacion

Las librerias externas no se almacenan en Git. Se descargan mediante el script
incluido en el proyecto.

1. Abrir una terminal en `libraries`
2. Ejecutar:

```powershell
python download-libraries.py
```

3. Abrir `project/visual-studio-2022/OpenGL example.sln`
4. Seleccionar `Debug | x64` o `Release | x64`
5. Pulsar el boton de ejecutar de Visual Studio

El proyecto configura automaticamente como directorio de trabajo
`binaries/MyLandscape`, donde se encuentran la escena, los shaders y los assets.

## Controles

| Entrada | Accion |
| --- | --- |
| `W` | Avanzar |
| `S` | Retroceder |
| `A` | Moverse a la izquierda |
| `D` | Moverse a la derecha |
| `Espacio` | Subir |
| `Control izquierdo` | Bajar |
| Movimiento del raton | Orientar la camara |
| `Escape` | Cerrar la aplicacion |

## Caracteristicas

- Terreno generado desde un heightmap en escala de grises
- Normales calculadas para la iluminacion del terreno
- Grafo de escena con transformaciones jerarquicas
- Camara integrada como nodo del grafo
- Carga propia de mallas OBJ con posiciones y coordenadas UV
- Instancias de malla que comparten la geometria almacenada en GPU
- Texturas RGB y RGBA con mipmaps
- Billboards transparentes orientados hacia la camara
- Ordenacion de transparencias de atras hacia delante
- Luz direccional animada con iluminacion ambiental, difusa y especular
- Skybox mediante cubemap
- Postprocesado con correccion gamma y vignette
- Redimensionado de viewport y framebuffer
- Frustum culling y back-face culling
- Reduccion de cambios de textura y VAO
- Compilacion con nivel de avisos `/W4`

## Arquitectura

`App` gestiona el bucle principal, la entrada y el redimensionado. `Scene`
mantiene los nodos y los datos cargados desde el archivo `.scene`. `Renderer`
prepara los recursos OpenGL y ejecuta las distintas pasadas de renderizado.

Las transformaciones se centralizan en `Node`. Cada nodo contiene posicion,
rotacion y escala, y `get_uniform_matrix()` acumula la transformacion de todos
sus padres.

```text
root
|-- camera
`-- environment
    |-- terrain
    |-- rocks
    |   |-- rock_01
    |   |-- rock_02
    |   `-- rock_03
    |-- mesh_rock_01
    |-- mesh_rock_02
    `-- mesh_rock_03
```

## Estructura

```text
binaries/MyLandscape/
|-- assets/
|-- shaders/
`-- OpenGL example.exe
code/
documents/
libraries/
project/visual-studio-2022/
```

La sintaxis del archivo de escena se documenta en
[`documents/scene-format.md`](documents/scene-format.md). Las optimizaciones se
detallan en
[`documents/opengl-optimizations.md`](documents/opengl-optimizations.md).

## Documentacion adicional

- [Correspondencia con el enunciado](documents/evaluation-mapping.md)
- [Atribuciones de recursos](documents/asset-credits.md)
- [Checklist de entrega](documents/delivery-checklist.md)

## Estado de compilacion

El proyecto se ha comprobado en Visual Studio 2022 en las configuraciones
`Debug | x64` y `Release | x64`, ambas con nivel de avisos `/W4`.

