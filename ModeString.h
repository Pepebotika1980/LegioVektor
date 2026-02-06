#pragma once
#include "IEngine.h"

class ModeString : public IEngine {
public:
  void Init(float sample_rate) override {
    str_.Init(sample_rate);
    filter_.Init(sample_rate);
    filter_.SetRes(0.2f);
  }

  void Process(float in_l, float in_r, float *out_l, float *out_r) override {
    str_.SetFreq(freq_);
    str_.SetBrightness(brightness_);
    str_.SetDamping(damping_);
    str_.SetStructure(structure_);

    float sig = str_.Process();

    filter_.Process(sig);
    float f_out = (filter_mode_ == 0)
                      ? filter_.Low()
                      : ((filter_mode_ == 1) ? filter_.Band() : filter_.High());

    *out_l = *out_r = f_out;
  }

  void UpdateControls(float k1, float k2, float k3, int s1, int s2,
                      bool secondary) override {
    filter_mode_ = s2;

    if (!secondary) {
      // CAPA NORMAL
      damping_ = k1;    // Top: Damping
      brightness_ = k2; // Mid: Brightness
      filter_.SetFreq(fmap(k3, 20.0f, 12000.0f, Mapping::LOG)); // Bot: CUTOFF
    } else {
      // CAPA SECUNDARIA
      structure_ = k1;            // Top: Structure
      filter_.SetRes(k2 * 0.95f); // Mid: RESONANCE
      filter_.SetDrive(k3);       // Bot: DRIVE
    }
  }

  void Trigger() { str_.Trig(); }

  void SetFreq(float f) override { freq_ = f; }

private:
  StringVoice str_;
  Svf filter_;
  float freq_;
  float damping_ = 0.5f;
  float brightness_ = 0.5f;
  float structure_ = 0.5f;
  int filter_mode_ = 0;
};
