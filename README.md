# LZ Plugins – 6 en 1 (fase 1)

Esqueleto del plugin VST3 con JUCE 8. Esta versión compila la interfaz completa en formato 3x2 y el primer módulo (Saundy) con DSP real. Los otros cinco módulos aparecen en la interfaz marcados como PENDIENTE; no tienen controles simulados.

## Estructura

```
LZPlugins/
├── CMakeLists.txt
├── README.md
└── Source/
    ├── PluginProcessor.h / .cpp   Parámetros, BPM del host, audio y guardado de estado
    ├── PluginEditor.h / .cpp      Interfaz: cuadrícula 3x2 de los seis módulos
    └── dsp/
        └── SaundyDSP.h            Eco/stutter sincronizado al tempo (módulo 1)
```

## Estado de los módulos

| # | Módulo | Estado |
|---|--------|--------|
| 1 | Saundy | Fase 1: delay/stutter sincronizado, mezcla y feedback. Pendiente: reverse vocal, reverse reverb y captura de fragmento |
| 2 | VoxFreak | Pendiente: pincel sobre la forma de onda, reverse, swells, robot, warp |
| 3 | Pumperduck | Pendiente: sidechain y ducking con editor de curvas, activación MIDI |
| 4 | 808PRO | Pendiente: saturación, drive, subgraves, punch |
| 5 | VOXGOD PRO | Pendiente: cadena vocal completa (EQ, compresor, de-esser, reverb, delay) |
| 6 | ELIXIR | Pendiente: loudness, ancho estéreo, limitación de picos, medidor |

Los parámetros de los módulos pendientes no se han creado todavía, para no exponer controles sin función.

## Requisitos (Windows 10/11)

- Visual Studio 2022 con la carga de trabajo "Desarrollo para el escritorio con C++".
- CMake 3.22 o superior.
- Git (CMake descarga JUCE automáticamente).

## Compilación

Desde PowerShell, dentro de la carpeta `LZPlugins`:

```
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

El VST3 queda en:

```
build\LZPlugins_artefacts\Release\VST3\LZ Plugins.vst3
```

## Instalación en FL Studio

1. Copia `LZ Plugins.vst3` en `C:\Program Files\Common Files\VST3\`.
2. En FL Studio, ve a Opciones > Gestionar plugins, pulsa "Buscar de nuevo" y marca la carpeta VST3 si hace falta.
3. Carga "LZ Plugins" como efecto en un mezclador.

## Notas importantes

- **Un solo VST3 o uno por módulo:** la especificación describe una suite con seis módulos en una sola interfaz. Esta versión genera un único VST3 llamado "LZ Plugins". Si quieres que cada módulo sea un VST3 independiente ("LZ Saundy Plugin", etc.), hay que crear un proyecto por módulo que comparta el DSP y la interfaz.
- **Licencia de JUCE:** JUCE es gratuito para uso personal o de empresas pequeñas bajo sus términos; para distribuir un producto comercial conviene revisar la licencia vigente en juce.com antes de vender.
- **Pruebas:** este código no se ha compilado ni probado dentro de FL Studio todavía. Si el compilador marca errores, pega el mensaje completo y se corrigen.
- **Próximos pasos:** suavizado de parámetros (evita clics al mover perillas), reverse vocal en Saundy, y después el módulo VoxFreak.
