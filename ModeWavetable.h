#pragma once
#include "IEngine.h"

class ModeWavetable : public IEngine {
public:
  void Init(float sample_rate) override {
    osc_.Init(sample_rate);
    osc_.SetWaveshape(0.0f);
    osc_.SetPW(0.5f);
    filter_.Init(sample_rate);
    filter_.SetRes(0.2f);
  }

  void Process(float in_l, float in_r, float *out_l, float *out_r) override {
    osc_.SetFreq(freq_ * detune_offset_);
    osc_.SetWaveshape(shape_);
    osc_.SetPW(pw_);

    float sig = osc_.Process();

    filter_.Process(sig);

    float f_out;
    if (filter_mode_ == 0)
      f_out = filter_.Low();
    else if (filter_mode_ == 1)
      f_out = filter_.Band();
    else
      f_out = filter_.High();

    *out_l = *out_r = f_out;
  }

  void UpdateControls(float k1, float k2, float k3, int s1, int s2,
                      bool secondary) override {
    filter_mode_ = s2; // Switch 2: LP, BP, HP

    // Switch 1: Octave
    float octave_map[] = {0.5f, 1.0f, 2.0f};
    detune_offset_ = octave_map[s1];

    if (!secondary) {
      // CAPA NORMAL
      shape_ = k1;                  // Top: Morph
      pw_ = fmap(k2, 0.05f, 0.95f); // Mid: PW (Engine Parameter 2)
      filter_.SetFreq(fmap(k3, 20.0f, 12000.0f, Mapping::LOG)); // Bot: CUTOFF
    } else {
      // CAPA SECUNDARIA
      reverb_send_ = k1;          // Top: Reverb Send
      filter_.SetRes(k2 * 0.95f); // Mid: RESONANCE
      filter_.SetDrive(k3);       // Bot: DRIVE
    }
  }

  void SetFreq(float f) override { freq_ = f; }

private:
  VariableShapeOscillator osc_;
  Svf filter_;
  float freq_;
  float shape_;
  float pw_ = 0.5f;
  float detune_offset_ = 1.0f;
  float reverb_send_ = 0.1f;
  int filter_mode_ = 0;
};
