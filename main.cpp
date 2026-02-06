#include "IEngine.h"
#include "ModeFM.h"
#include "ModeString.h"
#include "ModeSwarm.h"
#include "ModeWavetable.h"
#include "daisy_legio.h"
#include "daisysp.h"
#include <new>

using namespace daisy;
using namespace daisysp;

DaisyLegio hw;

// Engines
ModeWavetable engine_wt;
ModeFM engine_fm;
ModeSwarm engine_swarm;
ModeString engine_string;
IEngine *engines[] = {&engine_wt, &engine_fm, &engine_swarm, &engine_string};

enum FxEngine { ENG_WT, ENG_FM, ENG_SWARM, ENG_STRING };
FxEngine current_engine = ENG_WT;

enum UiState { UI_NORMAL, UI_SECONDARY, UI_ENVELOPE };
UiState ui_state = UI_NORMAL;

// Timings
uint32_t encoder_press_start = 0;
static constexpr uint32_t kLongPressSecondary = 2000; // 2 seconds
static constexpr uint32_t kLongPressEnvelope = 4000;  // 4 seconds

// Envelope ADR Parameters
float env_attack = 0.01f;
float env_decay = 0.5f;
float env_release = 0.5f;
Adsr envelope;

// 1V/Oct and Gate
float current_pitch = 440.0f;
float env_out = 0.0f;
bool last_gate_state = false;

// Master Effects for "High Quality"
ReverbSc reverb;
float reverb_send = 0.1f;

void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out,
                   size_t size) {
  hw.ProcessAnalogControls();

  // 1. Inputs Mapping (Bypass = 1V/Oct, Res = Gate)
  // Bypass jack value for Pitch tracking
  float pitch_cv = hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_BYPASS);
  float midi_note = fmap(pitch_cv, 24.0f, 84.0f); // 5 Octaves C0 to C5
  current_pitch = mtof(midi_note);

  // Res jack value for Gate
  float gate_cv = hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_MID);
  bool gate_state = gate_cv > 0.5f;

  if (gate_state && !last_gate_state) {
    envelope.Retrigger(false);
    if (current_engine == ENG_STRING)
      engine_string.Trigger();
  }
  last_gate_state = gate_state;

  // 2. Engine Update
  for (int i = 0; i < 4; i++) {
    engines[i]->SetFreq(current_pitch);
  }

  for (size_t i = 0; i < size; i++) {
    float sig_l = 0.0f, sig_r = 0.0f;

    env_out = envelope.Process(gate_state);

    // Process current engine
    engines[current_engine]->Process(0, 0, &sig_l, &sig_r);

    // Apply Envelope
    sig_l *= env_out;
    sig_r *= env_out;

    // High Quality Reverb
    float rev_l, rev_r;
    reverb.Process(sig_l * reverb_send, sig_r * reverb_send, &rev_l, &rev_r);

    out[0][i] = sig_l + rev_l;
    out[1][i] = sig_r + rev_r;
  }
}

int main(void) {
  hw.Init();
  hw.StartAdc();
  float sample_rate = hw.AudioSampleRate();

  // Init Engines
  for (int i = 0; i < 4; i++) {
    engines[i]->Init(sample_rate);
  }

  // Init Envelope (ADR mode using ADSR with Sustain=0)
  envelope.Init(sample_rate);
  envelope.SetSustainLevel(0.0f);

  // Init Effects
  reverb.Init(sample_rate);
  reverb.SetFeedback(0.85f);
  reverb.SetLpFreq(12000.0f);

  hw.StartAudio(AudioCallback);

  uint32_t led_tick = 0;
  bool blink_state = false;

  while (1) {
    hw.ProcessDigitalControls();
    led_tick = System::GetNow();

    // 1. Encoder Handling (Press)
    if (hw.encoder.Pressed()) {
      if (encoder_press_start == 0) {
        encoder_press_start = System::GetNow();
      } else {
        uint32_t duration = System::GetNow() - encoder_press_start;
        if (duration >= kLongPressEnvelope) {
          // Pulse feedback or something?
        }
      }
    } else {
      if (encoder_press_start > 0) {
        uint32_t duration = System::GetNow() - encoder_press_start;
        if (duration >= kLongPressEnvelope) {
          // Toggle Envelope Mode
          if (ui_state == UI_ENVELOPE)
            ui_state = UI_NORMAL;
          else
            ui_state = UI_ENVELOPE;
        } else if (duration >= kLongPressSecondary) {
          // Toggle Secondary Mode
          if (ui_state == UI_SECONDARY)
            ui_state = UI_NORMAL;
          else
            ui_state = UI_SECONDARY;
        } else {
          // Short press: Change Engine
          current_engine = (FxEngine)((current_engine + 1) % 4);
          // If in secondary, maybe stay in secondary?
        }
      }
      encoder_press_start = 0;
    }

    // 2. Control Update
    float k1 = hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_TOP);
    float k2 = hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_MID);
    float k3 = hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_BOTTOM);
    int s1 = hw.sw[0].Read();
    int s2 = hw.sw[1].Read();

    if (ui_state == UI_ENVELOPE) {
      env_attack = fmap(k1, 0.001f, 2.0f, Mapping::LOG);
      env_decay = fmap(k2, 0.01f, 5.0f, Mapping::LOG);
      env_release = fmap(k3, 0.01f, 5.0f, Mapping::LOG);

      envelope.SetAttackTime(env_attack);
      envelope.SetDecayTime(env_decay);
      envelope.SetReleaseTime(env_release);
    } else {
      bool is_secondary = (ui_state == UI_SECONDARY);
      engines[current_engine]->UpdateControls(k1, k2, k3, s1, s2, is_secondary);
    }

    // 3. LED Logic
    float r = 0, g = 0, b = 0;
    // Base Colors
    switch (current_engine) {
    case ENG_WT:
      r = 1.0f;
      g = 0.0f;
      b = 0.0f;
      break; // Red
    case ENG_FM:
      r = 0.0f;
      g = 1.0f;
      b = 0.0f;
      break; // Green
    case ENG_SWARM:
      r = 0.0f;
      g = 0.0f;
      b = 1.0f;
      break; // Blue
    case ENG_STRING:
      r = 1.0f;
      g = 1.0f;
      b = 1.0f;
      break; // White
    }

    if (ui_state == UI_ENVELOPE) {
      r = 1.0f;
      g = 1.0f;
      b = 0.0f; // Yellow
    }

    // Blink Logic (500ms period)
    blink_state = (led_tick % 500) < 250;
    if ((ui_state != UI_NORMAL) && !blink_state) {
      r = g = b = 0;
    }

    hw.SetLed(DaisyLegio::LED_LEFT, r, g, b);
    hw.SetLed(DaisyLegio::LED_RIGHT, r, g, b);
    hw.UpdateLeds();

    System::Delay(1);
  }
}
