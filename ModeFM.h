#pragma once
#include "IEngine.h"

class ModeFM : public IEngine {
public:
  void Init(float sample_rate) override {
    fm_.Init(sample_rate);
    fm_.SetRatio(1.0f);
    fm_.SetIndex(1.0f);
    filter_.Init(sample_rate);
    filter_.SetRes(0.2f);
    filter_.SetDrive(0.0f);
  }

  void Process(float in_l, float in_r, float *out_l, float *out_r) override {
    fm_.SetFrequency(freq_);
    fm_.SetRatio(ratio_);
    fm_.SetIndex(index_);

    float sig = fm_.Process();

    // Apply internal filter
    filter_.Process(sig);

    float f_out;
    if (filter_mode_ == 0)
      f_out = filter_.Low();
    else if (filter_mode_ == 1)
      f_out = filter_.Notch();
    else
      f_out = filter_.High();

    *out_l = *out_r = f_out;
  }

  void UpdateControls(float k1, float k2, float k3, int s1, int s2,
                      bool secondary) override {
    filter_mode_ = s2; // Switch 2: LP, Notch, HP

    if (!secondary) {
      // CAPA NORMAL
      index_ = k1 * 10.0f; // Top: Modulation Index (Param 1)
      ratio_ = fmap(k2, 0.5f, 8.0f, Mapping::LOG); // Mid: Ratio (Param 2)
      filter_.SetFreq(fmap(k3, 20.0f, 12000.0f, Mapping::LOG)); // Bot: CUTOFF
    } else {
      // CAPA SECUNDARIA
      feedback_ = k1;             // Top: Feedback / Modulation (Param 1 Sec)
      filter_.SetRes(k2 * 0.95f); // Mid: RESONANCE
      filter_.SetDrive(k3);       // Bot: DRIVE
    }
  }

  void SetFreq(float f) override { freq_ = f; }

private:
  Fm2 fm_;
  Svf filter_;
  float freq_;
  float ratio_ = 1.0f;
  float index_ = 1.0f;
  float feedback_ = 0.0f;
  int filter_mode_ = 0;
};
