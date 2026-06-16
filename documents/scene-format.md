# Formato de escena

La escena se describe en `assets/scenes/landscape.scene`. Cada línea contiene una
instrucción y sus parámetros separados por espacios. Las líneas que comienzan por
`#` son comentarios.

Los nodos padre deben aparecer antes que sus hijos. Todos los nombres de nodo deben
ser únicos.

## Nodos genéricos

```text
node nombre padre px py pz rx ry rz sx sy sz
```

Estos nodos permiten agrupar elementos y aplicar transformaciones jerárquicas.
La posición y la escala se expresan en unidades de mundo. La rotación se expresa
en grados.

## Cámara

```text
camera camera padre px py pz yaw pitch
```

La escena debe contener una cámara. `yaw` y `pitch` se expresan en grados.

## Terreno

```text
terrain terrain padre px py pz rx ry rz sx sy sz
```

La geometría del terreno utiliza además estas propiedades:

```text
terrain_heightmap ruta
terrain_diffuse ruta
terrain_grid ancho alto
terrain_size ancho profundidad
terrain_max_height altura
```

## Rocas

```text
rock nombre padre textura px py pz rx ry rz sx sy sz
```

Cada roca es un nodo independiente. Su posición vertical se interpreta como un
desplazamiento sobre la altura del terreno. Durante la ejecución se orienta hacia
la cámara para funcionar como billboard.

## Mallas 3D

```text
mesh nombre padre modelo objeto textura px py pz rx ry rz sx sy sz
```

Cada malla es un nodo opaco independiente que carga un objeto de un archivo OBJ.
El campo `objeto` selecciona el nombre declarado con `o` dentro del archivo. Se
puede usar `-` para cargar todos los objetos. La posición vertical se interpreta
como un desplazamiento sobre la altura del terreno.

## Iluminación y skybox

```text
light_dir x y z
light_color r g b
skybox_dir ruta
skybox_faces derecha izquierda arriba abajo frente atras
```

El cargador rechaza entradas desconocidas, nombres duplicados, referencias a padres
que todavía no existen y escenas sin cámara, terreno o skybox.
