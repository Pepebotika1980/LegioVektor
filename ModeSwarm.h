#pragma once
#include "IEngine.h"

#define NUM_OSCS 7

class ModeSwarm : public IEngine {
public:
  void Init(float sample_rate) override {
    for (int i = 0; i < NUM_OSCS; i++) {
      oscs_[i].Init(sample_rate);
      oscs_[i].SetWaveform(Oscillator::WAVE_SAW);
      oscs_[i].SetAmp(1.0f / NUM_OSCS);
    }
  }

  void Process(float in_l, float in_r, float *out_l, float *out_r) override {
    float mix_l = 0.0f;
    float mix_r = 0.0f;

    for (int i = 0; i < NUM_OSCS; i++) {
      // Detune calculation
      float detune = (float)(i - (NUM_OSCS / 2)) * detune_amount_;
      oscs_[i].SetFreq(freq_ + detune);

      float sig = oscs_[i].Process();

      // Simple stereo spread
      float pan = (float)i / (NUM_OSCS - 1);
      mix_l += sig * (1.0f - pan);
      mix_r += sig * pan;
    }

    *out_l = mix_l;
    *out_r = mix_r;
  }

  void UpdateControls(DaisyLegio &hw) override {
    // Detune amount
    detune_amount_ = hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_BOTTOM) * 20.0f;
  }

  void SetFreq(float f) { freq_ = f; }

private:
  Oscillator oscs_[NUM_OSCS];
  float freq_;
  float detune_amount_ = 0.1f;
};
