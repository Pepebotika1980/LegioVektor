# LegioVektor

**Firmware de síntesis estéreo para módulo Eurorack Daisy Legio**

![Version](https://img.shields.io/badge/version-1.0.0-blue)
![Platform](https://img.shields.io/badge/platform-Daisy%20Seed-green)
![License](https://img.shields.io/badge/license-MIT-orange)

---

## 🎹 Descripción

LegioVektor es un firmware que transforma tu módulo **Daisy Legio** en una completa voz de sintetizador estéreo con 4 motores de síntesis distintos.

Diseñado para ser una fuente de sonido versátil y expresiva en tu sistema Eurorack, incluye seguimiento de pitch **1V/Oct**, una envolvente **AD** interna percusiva y un modo especial de "Shift" para esculpir el sonido con precisión.

1.  **Wavetable Morph**: Oscilador de forma variable (Sine -> Tri -> Saw).
2.  **Phase Modulation (FM)**: Síntesis FM de 2 operadores con ratio y timbre variable.
3.  **Swarm**: Super-saw masiva con 7 osciladores desafinados.
4.  **String**: Modelado físico de cuerdas (Karplus-Strong).

---

## ✨ Características

### Síntesis
- ✅ **4 Motores de Audio**: Desde bajos FM metálicos hasta pads Swarm y cuerdas pulsadas.
- ✅ **1V/Oct Tracking**: Calibrado para 5 octavas (C1 a C6).
- ✅ **Envolvente Interna**: Generador AD (Attack-Decay) disparado por la entrada Gate.
- ✅ **Shift Mode**: Capa de control secundaria para modificar la envolvente sin perder foco en la performance.

### Rendimiento
- ✅ **Salida Estéreo**: Todos los modos aprovechan el campo estéreo.
- ✅ **Eficiencia**: Optimizado para correr fluidamente en el hardware Daisy.
- ✅ **Modularidad**: Arquitectura de código basada en interfaces `IEngine` para fácil expansión.

---

## 🎚️ Controles

### 🎛 Interfaz Global
*   **Gate Input**: Dispara la nota y la envolvente interna.
*   **CV Input (Knob Top)**: Control de Pitch V/Oct (cuando el atenuador está arriba).
*   **Encoder (Pulsación Corta)**: Cambiar Motor de Síntesis (Ciclo 1-4).
*   **Encoder (Pulsación Larga > 3s)**: Activar/Desactivar **Shift Mode** (LEDs Amarillos).

### 🟡 Shift Mode (Edición de Envolvente)
Indicado por **LEDs AMARILLOS** parpadeando o fijos. Permite ajustar la respuesta dinámica de la voz.
*   **Knob Top**: Attack Time (0.005s a 2.0s).
*   **Knob Bottom**: Decay Time (0.01s a 5.0s).
*   **Encoder Giro**: Ajuste fino (Fine Tune) del Decay.

### 🔴 Mode 1: Wavetable Morph
Sonido analógico clásico con morphing continuo.
*   **Knob Top**: Pitch Base / Offset.
*   **Knob Bottom**: **Shape Morph** (Seno → Triángulo → Diente de Sierra).

### 🟢 Mode 2: FM (Phase Modulation)
Síntesis de 2 operadores para timbres metálicos y bajos profundos.
*   **Knob Top**: Pitch Base / Offset.
*   **Knob Bottom**: **FM Ratio** (Armónicos).
*   **Encoder Giro**: **FM Index** (Timbre/Brillo).

### 🔵 Mode 3: Swarm
Enjambre de osciladores para sonidos trance y leads masivos.
*   **Knob Top**: Pitch Base / Offset.
*   **Knob Bottom**: **Detune Amount** (Coro/Desafinación).

### ⚪️ Mode 4: String
Modelado físico de cuerda pulsada (Karplus-Strong). Requiere trigger en Gate.
*   **Knob Top**: Pitch Base / Offset.
*   **Knob Bottom**: **Brightness** (Filtro de amortiguación).

---

## 🚀 Instalación

### Requisitos
- Hardware Daisy Legio
- Daisy Toolchain instalada (libDaisy, DaisySP)

### Compilación y Falsheo
Este proyecto usa un `Makefile` estándar de Daisy.

1. **Compilar**:
   ```bash
   cd LegioVektor
   make
   ```

2. **Flashear (DFU Mode - Reset + Boot)**:
   ```bash
   make program-dfu
   ```

---

## 🔧 Arquitectura Técnica

### Estructura de Archivos
```
LegioVektor/
├── main.cpp                  # Lógica principal, IO y Máquina de Estados
├── IEngine.h                 # Interfaz polimórfica para motores
├── ModeWavetable.h           # Implementación Motor 1
├── ModeFM.h                  # Implementación Motor 2
├── ModeSwarm.h               # Implementación Motor 3
├── ModeString.h              # Implementación Motor 4
└── Makefile                  # Configuración de compilación
```

---

## 📖 Documentación Adicional

- **[walkthrough.md](walkthrough.md)** - Guía paso a paso del desarrollo y detalles de implementación.

---

## 🙏 Créditos

- **Desarrollo**: Xavi SolNig
- **Asistencia IA**: Antigravity (Google DeepMind)
- **Librerías**: Electrosmith DaisySP & libDaisy
- **Hardware**: Noise Engineering Legio

---

**Hecho con ❤️ para la comunidad Eurorack**
