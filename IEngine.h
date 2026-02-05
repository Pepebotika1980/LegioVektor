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
  virtual void UpdateControls(DaisyLegio &hw) = 0;
};
