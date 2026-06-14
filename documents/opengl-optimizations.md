# Optimizaciones OpenGL

## Frustum culling

El renderer extrae los seis planos del frustum a partir de la matriz de vista y
proyeccion. Las mallas 3D y los billboards utilizan esferas envolventes para
descartar objetos que quedan completamente fuera de la camara antes de enviar
draw calls a OpenGL.

## Back-face culling

El terreno y las mallas opacas se renderizan con `GL_CULL_FACE` y
`GL_BACK`. Los billboards se dibujan sin esta optimizacion porque su
transparencia debe funcionar desde cualquier orientacion.

## Recursos compartidos

Las instancias que utilizan el mismo archivo OBJ y el mismo objeto interno
comparten un unico VAO y VBO. En la escena actual hay tres instancias de roca,
pero el modelo se carga y se almacena en GPU una sola vez.

## Reduccion de cambios de estado

Las mallas visibles se ordenan por textura y geometria. El renderer conserva la
ultima textura 2D y el ultimo VAO enlazados para evitar llamadas redundantes a
`glBindTexture` y `glBindVertexArray`.

Los billboards transparentes mantienen el orden de atras hacia delante para no
romper el blending, pero reutilizan un unico VAO y evitan enlazar de nuevo una
textura cuando coincide con la anterior.

## Trabajo por vertice

La matriz normal se calcula una vez por objeto en CPU y se envia al shader como
uniform. De este modo no se evalua `transpose(inverse(uModel))` para cada
vertice del terreno y de las mallas.
