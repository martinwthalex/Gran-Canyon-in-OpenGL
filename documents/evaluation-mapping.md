# Correspondencia con el enunciado

Este documento relaciona los apartados tecnicos de la practica con su
implementacion dentro del proyecto.

| Apartado | Implementacion | Archivos principales |
| --- | --- | --- |
| Repositorio | Historial Git y proyecto reproducible sin librerias generadas | `.gitignore`, `libraries/download-libraries.py` |
| Ausencia de avisos | Debug y Release configurados con `/W4` | `project/visual-studio-2022/OpenGL example.vcxproj` |
| Calidad y encapsulacion | Clases separadas para ventana, escena, renderer y recursos GPU | `code/` |
| Terreno por elevacion | Malla generada desde heightmap, indices y normales | `code/Terrain.cpp` |
| Grafo de escena | Jerarquia, propiedad de hijos y matrices locales y globales | `code/Node.hpp`, `code/Scene.cpp` |
| Camara | Movimiento libre, raton, perspectiva y nodo transformable | `code/camera.cpp` |
| Texturas | Carga RGB y RGBA, mipmaps, cubemap y cache por ruta | `code/opengl-recipes.hpp`, `code/Renderer.cpp` |
| Transparencias | Alpha discard, blending, depth mask y ordenacion por distancia | `code/Renderer.cpp`, `binaries/MyLandscape/shaders/vegetation.frag` |
| Iluminacion | Luz direccional animada, componentes ambiental, difusa y especular | `code/Scene.cpp`, `binaries/MyLandscape/shaders/terrain.frag`, `binaries/MyLandscape/shaders/mesh.frag` |
| Skybox | Cubemap de seis caras y pasada con profundidad adaptada | `code/Skybox.cpp`, `binaries/MyLandscape/shaders/skybox.vert`, `binaries/MyLandscape/shaders/skybox.frag` |
| Postprocesado | FBO, textura de color, depth buffer, gamma y vignette | `code/PostProcess.cpp`, `binaries/MyLandscape/shaders/post.frag` |
| Optimizacion OpenGL | Frustum culling, back-face culling, recursos compartidos y cache de bindings | `code/Renderer.cpp`, `documents/opengl-optimizations.md` |

## Flujo de renderizado

1. Se actualiza la camara y la animacion de la luz
2. Se calculan los objetos visibles mediante frustum culling
3. Se renderiza el terreno
4. Se renderizan las mallas opacas
5. Se ordenan y renderizan los billboards transparentes
6. Se renderiza el skybox
7. Se aplica el postprocesado sobre la imagen del framebuffer

## Comprobaciones de robustez

- El cargador rechaza entradas desconocidas y jerarquias invalidas
- Los nombres de nodo deben ser unicos
- Se comprueba la carga del terreno, mallas, texturas y cubemap
- Se comprueba que el framebuffer este completo
- Los errores de inicio se propagan mediante excepciones
- El framebuffer se recrea al cambiar el tamaño de la ventana
