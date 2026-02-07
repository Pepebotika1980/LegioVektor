#pragma once
#include "IEngine.h"
#include <math.h> // for tanhf

class ModeFM : public IEngine {
public:
  void Init(float sample_rate) override {
    fm_.Init(sample_rate);
    fm_.SetRatio(1.0f);
    fm_.SetIndex(1.0f);
    filter_.Init(sample_rate);
    filter_.SetRes(0.2f);
    filter_.SetDrive(0.3f); // Warmth

    // Defaults
    ratio_ = 1.0f;
    index_ = 1.0f;
    feedback_ = 0.0f;
    reverb_send_ = 0.2f;
    delay_send_ = 0.0f;

    // Init Soft Knobs
    knob_ratio_.Init(0.1f);
    knob_cutoff_.Init(0.5f);
    knob_delay_.Init(0.0f);
    knob_res_.Init(0.2f);
  }

  void Process(float in_l, float in_r, float *out_l, float *out_r) override {
    fm_.SetFrequency(freq_ * octave_mult_);
    fm_.SetRatio(ratio_);
    fm_.SetIndex(index_);

    float sig = fm_.Process();

    // Apply internal filter
    filter_.Process(sig);

    float f_out;
    if (filter_mode_ == 1)
      f_out = filter_.Low();
    else if (filter_mode_ == 2)
      f_out = filter_.High();
    else
      f_out = filter_.Notch();

    // Warm Limiter / Compressor
    float limit_out = tanhf(f_out * 1.5f);
    *out_l = *out_r = limit_out;
  }

  void UpdateControls(float enc_inc, float k_top, float k_bot, int s1, int s2,
                      bool secondary) override {
    filter_mode_ = s2;

    // Octave Switch
    float octave_map[] = {1.0f, 0.5f, 2.0f};
    if (s1 >= 0 && s1 < 3)
      octave_mult_ = octave_map[s1];
    else
      octave_mult_ = 1.0f;

    if (!secondary) {
      // Unlatch Secondary
      knob_delay_.Unlatch();
      knob_res_.Unlatch();

      // Encoder: Index (Accumulate)
      index_ += enc_inc * 10.0f;
      if (index_ < 0.0f)
        index_ = 0.0f;
      else if (index_ > 20.0f)
        index_ = 20.0f;

      // Top: Ratio
      float raw_rat = knob_ratio_.Process(k_top);
      ratio_ = fmap(raw_rat, 0.5f, 8.0f, Mapping::LOG);

      // Bot: Cutoff
      float raw_cut = knob_cutoff_.Process(k_bot);
      filter_.SetFreq(fmap(raw_cut, 20.0f, 12000.0f, Mapping::LOG));
    } else {
      // Unlatch Primary
      knob_ratio_.Unlatch();
      knob_cutoff_.Unlatch();

      // Encoder: Reverb (Accumulate)
      reverb_send_ += enc_inc;
      if (reverb_send_ < 0.0f)
        reverb_send_ = 0.0f;
      else if (reverb_send_ > 1.0f)
        reverb_send_ = 1.0f;

      // Top: Delay
      delay_send_ = knob_delay_.Process(k_top);

      // Bot: Resonance
      float res = knob_res_.Process(k_bot);
      filter_.SetRes(res * 0.95f);
    }
  }

  void SetFreq(float f) override { freq_ = f; }
  float GetReverbAmount() override { return reverb_send_; }
  float GetDelayAmount() override { return delay_send_; }

private:
  Fm2 fm_;
  Svf filter_;
  float freq_;
  float octave_mult_ = 1.0f;

  float ratio_ = 1.0f;
  float index_ = 1.0f;
  float feedback_ = 0.0f;
  float reverb_send_ = 0.2f;
  float delay_send_ = 0.0f;
  int filter_mode_ = 0;

  SoftKnob knob_ratio_;
  SoftKnob knob_cutoff_;
  SoftKnob knob_delay_;
  SoftKnob knob_res_;
};
