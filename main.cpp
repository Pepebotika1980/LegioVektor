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

enum FxMode { MODE_WT, MODE_FM, MODE_SWARM, MODE_STRING };
FxMode current_mode = MODE_WT;

// Shift Mode (Envelope ADR)
bool shift_mode = false;
uint32_t encoder_press_start = 0;
static constexpr uint32_t kLongPressTime = 3000; // 3 seconds

// ADR Parameters
float env_attack = 0.01f;
float env_decay = 0.5f;
float env_decay_fine = 0.0f;

// 1V/Oct and Gate
float current_pitch = 440.0f;
float env_out = 0.0f;
AdEnv envelope;
bool last_gate_state = false;

// Engine Parameters via Encoder
float eng_param_fm_index = 1.0f;

// LED states (since GetLed doesn't exist)
float led_r = 0, led_g = 0, led_b = 0;

void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out,
                   size_t size) {
  hw.ProcessAnalogControls();

  // 1V/Oct Tracking (CV 1 is Top Knob / CV Input)
  float cv_val = hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_TOP);
  float midi_note =
      daisysp::fmap(cv_val, 36.0f, 96.0f); // 5 Octaves from C1 to C6
  current_pitch = daisysp::mtof(midi_note);

  // Gate Handling
  bool gate_state = hw.Gate();
  if (gate_state && !last_gate_state) {
    envelope.Trigger();
    if (current_mode == MODE_STRING)
      engine_string.Trigger();
  }
  last_gate_state = gate_state;

  for (size_t i = 0; i < size; i++) {
    float out_l = 0.0f, out_r = 0.0f;

    env_out = envelope.Process();

    // Update frequencies before processing
    engine_wt.SetFreq(current_pitch);
    engine_fm.SetFreq(current_pitch);
    engine_swarm.SetFreq(current_pitch);
    engine_string.SetFreq(current_pitch);

    // Map encoder params
    engine_fm.SetIndex(eng_param_fm_index);

    // Process based on current mode
    switch (current_mode) {
    case MODE_WT:
      engine_wt.Process(0, 0, &out_l, &out_r);
      break;
    case MODE_FM:
      engine_fm.Process(0, 0, &out_l, &out_r);
      break;
    case MODE_SWARM:
      engine_swarm.Process(0, 0, &out_l, &out_r);
      break;
    case MODE_STRING:
      engine_string.Process(0, 0, &out_l, &out_r);
      break;
    }

    // Apply Envelope
    out_l *= env_out;
    out_r *= env_out;

    out[0][i] = out_l;
    out[1][i] = out_r;
  }
}

int main(void) {
  hw.Init();
  hw.StartAdc();
  float sample_rate = hw.AudioSampleRate();

  // Init Engines
  engine_wt.Init(sample_rate);
  engine_fm.Init(sample_rate);
  engine_swarm.Init(sample_rate);
  engine_string.Init(sample_rate);

  // Init Envelope
  envelope.Init(sample_rate);
  envelope.SetMax(1.0f);
  envelope.SetMin(0.0f);
  envelope.SetCurve(0.0f);

  hw.StartAudio(AudioCallback);

  while (1) {
    hw.ProcessDigitalControls();

    // 1. Encoder Turn Handling
    float inc = hw.encoder.Increment();
    if (shift_mode) {
      env_decay_fine =
          daisysp::fclamp(env_decay_fine + inc * 0.01f, -0.5f, 0.5f);
    } else {
      switch (current_mode) {
      case MODE_FM:
        eng_param_fm_index =
            daisysp::fclamp(eng_param_fm_index + inc * 0.2f, 0.0f, 10.0f);
        break;
      default:
        break;
      }
    }

    // 2. Encoder Press Logic
    if (hw.encoder.Pressed()) {
      if (encoder_press_start == 0) {
        encoder_press_start = System::GetNow();
      } else if (System::GetNow() - encoder_press_start > kLongPressTime) {
        shift_mode = !shift_mode;
        encoder_press_start = 0xFFFFFFFF;
      }
    } else {
      if (encoder_press_start > 0 && encoder_press_start != 0xFFFFFFFF) {
        if (!shift_mode) {
          current_mode = (FxMode)((current_mode + 1) % 4);
        }
      }
      encoder_press_start = 0;
    }

    // 3. Update Controls
    if (shift_mode) {
      float k_top = hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_TOP);
      env_attack = daisysp::fmap(k_top, 0.005f, 2.0f, daisysp::Mapping::LOG);
      float k_bot = hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_BOTTOM);
      env_decay = daisysp::fmap(k_bot, 0.01f, 5.0f, daisysp::Mapping::LOG);

      envelope.SetTime(daisysp::ADENV_SEG_ATTACK, env_attack);
      envelope.SetTime(
          daisysp::ADENV_SEG_DECAY,
          daisysp::fclamp(env_decay + env_decay_fine, 0.01f, 5.0f));
    } else {
      engine_wt.UpdateControls(hw);
      engine_fm.UpdateControls(hw);
      engine_swarm.UpdateControls(hw);
      engine_string.UpdateControls(hw);
    }

    // 4. LED Logic
    if (shift_mode) {
      led_r = 1.0f;
      led_g = 1.0f;
      led_b = 0.0f; // Yellow
    } else {
      switch (current_mode) {
      case MODE_WT:
        led_r = 1.0f;
        led_g = 0.0f;
        led_b = 0.0f;
        break; // Red
      case MODE_FM:
        led_r = 0.0f;
        led_g = 1.0f;
        led_b = 0.0f;
        break; // Green
      case MODE_SWARM:
        led_r = 0.0f;
        led_g = 0.0f;
        led_b = 1.0f;
        break; // Blue
      case MODE_STRING:
        led_r = 1.0f;
        led_g = 1.0f;
        led_b = 1.0f;
        break; // White
      }
    }
    hw.SetLed(DaisyLegio::LED_LEFT, led_r, led_g, led_b);
    hw.SetLed(DaisyLegio::LED_RIGHT, led_r, led_g, led_b);
    hw.UpdateLeds();

    System::Delay(1);
  }
}
