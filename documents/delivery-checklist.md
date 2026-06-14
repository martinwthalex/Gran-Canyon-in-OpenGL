# Checklist de entrega

## Preparacion limpia

- [ ] Clonar el repositorio en una carpeta nueva
- [ ] Ejecutar `python download-libraries.py` desde `libraries`
- [ ] Comprobar que las carpetas descargadas no aparecen en Git
- [ ] Abrir `project/visual-studio-2022/OpenGL example.sln`

## Compilacion

- [ ] Compilar `Debug | x64`
- [ ] Confirmar cero errores y cero avisos
- [ ] Compilar `Release | x64`
- [ ] Confirmar cero errores y cero avisos

## Ejecucion

- [ ] Pulsar Play desde Visual Studio
- [ ] Comprobar que se carga `assets/scenes/landscape.scene`
- [ ] Comprobar terreno, rocas 3D, billboards, skybox y postprocesado
- [ ] Probar movimiento con teclado y raton
- [ ] Redimensionar la ventana y comprobar el framebuffer
- [ ] Cerrar con `Escape`

## Repositorio

- [ ] Revisar `git status`
- [ ] Confirmar que no se incluyen carpetas descargadas de `libraries`
- [ ] Confirmar que `assets/Rock1.obj` esta versionado
- [ ] Confirmar que no hay archivos temporales de Visual Studio
- [ ] Revisar README, formato de escena y optimizaciones

## Creditos

- [ ] Recuperar o sustituir los assets cuya procedencia no esta registrada
- [ ] Añadir autor, URL y licencia de cada recurso visual
- [ ] No presentar recursos externos como autoria propia

