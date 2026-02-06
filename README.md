# Legio Vektor V2

**Firmware de síntesis estéreo profesional para módulo Eurorack Daisy Legio**

![Version](https://img.shields.io/badge/version-2.0.0-blue)
![Platform](https://img.shields.io/badge/platform-Daisy%20Legio-green)
![License](https://img.shields.io/badge/license-MIT-orange)

---

## 🎹 Descripción

**Legio Vektor V2** es una evolución mayor del firmware original que transforma tu módulo **Daisy Legio** en una potente voz de sintetizador estéreo con 4 motores de síntesis premium. 

Esta versión redefine la experiencia de usuario con un **layout de control estandarizado**, capas de control secundarias accesibles mediante tiempos de pulsación del encoder, y efectos de masterización (Reverb & Drive) integrados para una calidad de audio audiófila.

---

## ✨ Características Principales

*   ✅ **Layout Estandarizado**: Misma posición de controles para todos los motores. ¡Aprende uno, tócalos todos!
*   ✅ **6 Funciones por Motor**: 3 en la capa normal y 3 en la capa secundaria.
*   ✅ **Motores de Síntesis Premium**:
    1.  **Wavetable Morph**: Tabla de ondas con PWM.
    2.  **2-Op FM**: Síntesis FM clásica con feedback.
    3.  **Swarm**: Súper-oscilador de 7 voces con dispersión estéreo.
    4.  **String**: Modelado físico Karplus-Strong avanzado.
*   ✅ **Remapeo Eurorack Pro**:
    *   **Jack Bypass**: Entrada 1V/Oct (Pitch).
    *   **Jack Res**: Entrada de Gate (Disparo Envolvente).
*   ✅ **Efectos Maestros**: Reverb algorítmica de estudio y saturación modelada analógica.
*   ✅ **Control de Envolvente ADR**: Modo dedicado para esculpir el ataque, decaimiento y relajación.

---

## 🕹️ Guía de Navegación

El encoder central y los LEDs RGB gestionan toda la interfaz:

*   **Pulsación Corta**: Cicla entre los 4 Motores (Rojo, Verde, Azul, Blanco).
*   **Pulsar 2 Segundos**: Activa **CAPA SECUNDARIA**. Los LEDs del motor parpadean.
*   **Pulsar 4 Segundos**: Activa **MODO ENVOLVENTE**. LEDs Amarillos parpadeantes.

---

## ⚡ Esquema de Control Unificado

| Control | Capa Normal (Fijo) | Capa Secundaria (Parpadeo) |
| :--- | :--- | :--- |
| **TOP Knob** | Parámetro 1 (Timbre/Morph) | FX / Parámetro Especial |
| **MID Knob** | Parámetro 2 (Ratio/Spread) | **RESONANCIA** |
| **BOT Knob** | **CUTOFF (Filtro)** | **DRIVE (Saturación)** |

*   **Switch Derecho (S2)**: Tipo de Filtro (**LP / BP / HP**).
*   **Switch Izquierdo (S1)**: Función especial dedicada (Octava, Forma de onda, etc).

---

## ✉️ Modo Envolvente (LED Amarillo)

En este modo, los potenciómetros controlan el contorno dinámico:
1.  **TOP:** Attack (Ataque)
2.  **MID:** Decay (Decaimiento)
3.  **BOT:** Release (Relajación)

---

## 🚀 Instalación y Documentación

Para una guía detallada de todas las funciones, consulta el **[MANUAL_ES.md](MANUAL_ES.md)** incluido en el repositorio.

### Compilación y Falsheo
```bash
make
make program-dfu
```

---

## 🙏 Créditos

*   **Desarrollo**: Xavi SolNig
*   **Asistencia IA**: Antigravity (Google DeepMind)
*   **Hardware**: Noise Engineering Legio platform

---

**Hecho con ❤️ para la comunidad Eurorack**
