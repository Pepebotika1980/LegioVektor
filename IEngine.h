#pragma once
#include "daisy_legio.h"
#include "daisysp.h"

using namespace daisy;
using namespace daisysp;

class IEngine {
public:
  virtual ~IEngine() {}

  // Helper for Soft Takeover
  struct SoftKnob {
    float value_ = 0.0f;
    bool latched_ = true;

    void Init(float v) {
      value_ = v;
      latched_ = true;
    }

    float Process(float hw_val) {
      if (!latched_) {
        // Threshold window +/- 0.05
        if (hw_val > (value_ - 0.05f) && hw_val < (value_ + 0.05f)) {
          latched_ = true;
        }
      }
      if (latched_) {
        value_ = hw_val;
      }
      return value_;
    }

    void Unlatch() { latched_ = false; }
  };

  virtual void Init(float sample_rate) = 0;
  virtual void Process(float in_l, float in_r, float *out_l, float *out_r) = 0;

  virtual void UpdateControls(float enc_inc, float k_top, float k_bot, int s1,
                              int s2, bool secondary) = 0;

  virtual void SetFreq(float f) = 0;
  virtual float GetReverbAmount() { return 0.2f; }
  virtual float GetDelayAmount() { return 0.0f; }
};
