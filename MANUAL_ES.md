# Legio Vektor V2 - Manual de Usuario

Este firmware ha sido diseñado con un **Layout Estandarizado** para que sea extremadamente fácil de memorizar. Todos los motores siguen el mismo esquema de control.

## 🎛️ Conexiones
*   **Jack Bypass:** Entrada de Pitch (1V/Oct).
*   **Jack Res:** Entrada de Gate (Disparo Envolvente).

## 🕹️ Navegación
*   **Pulsación Corta:** Cambia de Motor.
*   **Pulsar 2s (Parpadeo Color):** Capa Secundaria.
*   **Pulsar 4s (Parpadeo Amarillo):** Modo Envolvente (ADR).

---

## ⚡ Esquema de Control Unificado
Para todos los motores de síntesis, la posición de los potenciómetros siempre controla lo mismo:

### 🟩 CAPA NORMAL (Fijo)
1.  **TOP:** Parámetro Primario del Motor (Morph, Índice, Detune, etc.)
2.  **MID:** Parámetro Secundario del Motor (PW, Ratio, Spread, Brightness)
3.  **BOT:** **CUTOFF** (Frecuencia de Corte del Filtro) siempre aquí.

### 🟦 CAPA SECUNDARIA (Parpadeo)
1.  **TOP:** FX / Modulación / Parámetro Especial.
2.  **MID:** **RESONANCIA** siempre aquí.
3.  **BOT:** **DRIVE / SATURACIÓN** siempre aquí.

---

## 🛠️ Detalle por Motor

### 1. Wavetable (Rojo)
*   **Normal:** Morph / Pulse Width / **Cutoff**
*   **Secundario:** Reverb / **Resonancia** / **Drive**

### 2. FM (Verde)
*   **Normal:** Índice FM / Ratio / **Cutoff**
*   **Secundario:** Feedback / **Resonancia** / **Drive**

### 3. Swarm (Azul)
*   **Normal:** Detune / Stereo Spread / **Cutoff**
*   **Secundario:** Balance / **Resonancia** / **Drive**

### 4. String (Blanco)
*   **Normal:** Damping / Brightness / **Cutoff**
*   **Secundario:** Structure / **Resonancia** / **Drive**

---

## 🎚️ Interruptores (Switches)
*   **Switch Derecho (S2):** Tipo de Filtro (**Paso Bajo / Paso Banda / Paso Alto**).
*   **Switch Izquierdo (S1):** Función especial (Octava en Rojo, Forma de onda en Azul).

---

## ✉️ Modo Envolvente (Amarillo)
1.  **TOP:** Attack (Ataque)
2.  **MID:** Decay (Decaimiento)
3.  **BOT:** Release (Relajación)
