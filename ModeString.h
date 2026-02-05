#pragma once
#include "IEngine.h"

class ModeString : public IEngine {
public:
  void Init(float sample_rate) override { string_.Init(sample_rate); }

  void Process(float in_l, float in_r, float *out_l, float *out_r) override {
    string_.SetFreq(freq_);
    string_.SetBrightness(brightness_);
    string_.SetDamping(damping_);

    float sig = string_.Process();
    *out_l = *out_r = sig;
  }

  void UpdateControls(DaisyLegio &hw) override {
    brightness_ = hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_BOTTOM);
    damping_ = 0.5f; // Fixed for now, can be mapped to encoder
  }

  void Trigger() { string_.Trig(); }

  void SetFreq(float f) { freq_ = f; }

private:
  StringVoice string_;
  float freq_;
  float brightness_ = 0.5f;
  float damping_ = 0.5f;
};
