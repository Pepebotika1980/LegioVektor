#pragma once
#include "IEngine.h"

class ModeWavetable : public IEngine {
public:
  void Init(float sample_rate) override {
    osc_.Init(sample_rate);
    osc_.SetWaveshape(0.0f);
    osc_.SetPW(0.5f);
  }

  void Process(float in_l, float in_r, float *out_l, float *out_r) override {
    osc_.SetFreq(freq_);
    osc_.SetWaveshape(shape_);
    osc_.SetPW(pw_);

    float sig = osc_.Process();
    *out_l = *out_r = sig;
  }

  void UpdateControls(DaisyLegio &hw) override {
    // Note: Frequency is handled by main.cpp 1V/Oct logic
    // But we can add a local offset or fine tune if needed

    // Shape: Sine -> Triangle -> Saw (0.0 to 1.0)
    shape_ = hw.GetKnobValue(DaisyLegio::CONTROL_KNOB_BOTTOM);
  }

  void SetFreq(float f) { freq_ = f; }

private:
  VariableShapeOscillator osc_;
  float freq_;
  float shape_;
  float pw_ = 0.5f;
};
