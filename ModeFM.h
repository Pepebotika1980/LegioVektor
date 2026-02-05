#pragma once
#include "IEngine.h"

class ModeFM : public IEngine {
public:
  void Init(float sample_rate) override {
    fm_.Init(sample_rate);
    fm_.SetRatio(1.0f);
    fm_.SetIndex(1.0f);
  }

  void Process(float in_l, float in_r, float *out_l, float *out_r) override {
    fm_.SetFrequency(freq_);
    fm_.SetRatio(ratio_);
    fm_.SetIndex(index_);

    float sig = fm_.Process();
    *out_l = *out_r = sig;
  }

  void UpdateControls(DaisyLegio &hw) override {
    // Ratio: 0.5 to 16.0
    ratio_ = daisysp::fmap(hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_BOTTOM),
                           0.5f, 16.0f, daisysp::Mapping::LOG);

    // Index: 0.0 to 10.0
    // We could use the encoder turn for Index if not in shift mode
  }

  void SetFreq(float f) { freq_ = f; }
  void SetIndex(float i) { index_ = i; }

private:
  Fm2 fm_;
  float freq_;
  float ratio_ = 1.0f;
  float index_ = 1.0f;
};
