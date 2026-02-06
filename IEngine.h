#pragma once
#include "daisy_legio.h"
#include "daisysp.h"

using namespace daisy;
using namespace daisysp;

class IEngine {
public:
  virtual ~IEngine() {}
  virtual void Init(float sample_rate) = 0;
  virtual void Process(float in_l, float in_r, float *out_l, float *out_r) = 0;
  virtual void UpdateControls(float k1, float k2, float k3, int s1, int s2, bool secondary) = 0;
  virtual void SetFreq(float f) = 0;
};
