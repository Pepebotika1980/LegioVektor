#pragma once
#include "IEngine.h"
#include <math.h> // for tanhf

class ModeSwarm : public IEngine {
public:
  void Init(float sample_rate) override {
    for (int i = 0; i < 7; i++) {
      oscs_[i].Init(sample_rate);
    }
    filter_.Init(sample_rate);
    filter_.SetRes(0.2f);

    detune_ = 0.1f;
    spread_ = 0.5f;
    osc_mix_l_ = 1.0f;
    osc_mix_r_ = 1.0f;
    reverb_send_ = 0.2f;
    delay_send_ = 0.0f;

    knob_spread_.Init(0.5f);
    knob_cutoff_.Init(0.5f);
    knob_delay_.Init(0.0f);
    knob_mix_.Init(1.0f);
  }

  void Process(float in_l, float in_r, float *out_l, float *out_r) override {
    float sig_l = 0;
    float sig_r = 0;

    for (int i = 0; i < 7; i++) {
      float s = oscs_[i].Process();
      float pan = (float)i / 6.0f;
      sig_l += s * (1.0f - pan);
      sig_r += s * pan;
    }

    sig_l *= 0.15f * osc_mix_l_;
    sig_r *= 0.15f * osc_mix_r_;

    filter_.Process(sig_l);
    float f_out_l =
        (filter_mode_ == 1)
            ? filter_.Low()
            : ((filter_mode_ == 2) ? filter_.High() : filter_.Band());

    filter_.Process(sig_r);
    float f_out_r =
        (filter_mode_ == 1)
            ? filter_.Low()
            : ((filter_mode_ == 2) ? filter_.High() : filter_.Band());

    // Warm Limiter / Compressor
    *out_l = tanhf(f_out_l * 1.5f);
    *out_r = tanhf(f_out_r * 1.5f);
  }

  void UpdateControls(float enc_inc, float k_top, float k_bot, int s1, int s2,
                      bool secondary) override {
    filter_mode_ = s2;

    int waveforms[] = {Oscillator::WAVE_SAW, Oscillator::WAVE_SQUARE,
                       Oscillator::WAVE_TRI};
    for (int i = 0; i < 7; i++)
      oscs_[i].SetWaveform(waveforms[s1]);

    if (!secondary) {
      knob_delay_.Unlatch();
      knob_mix_.Unlatch();

      // Enc: Detune (Accumulate)
      detune_ += enc_inc;
      if (detune_ < 0.0f)
        detune_ = 0.0f;
      else if (detune_ > 1.0f)
        detune_ = 1.0f;

      // Top: Spread
      spread_ = knob_spread_.Process(k_top);

      // Bot: Cutoff
      float raw_cut = knob_cutoff_.Process(k_bot);
      filter_.SetFreq(fmap(raw_cut, 20.0f, 12000.0f, Mapping::LOG));
    } else {
      knob_spread_.Unlatch();
      knob_cutoff_.Unlatch();

      // Enc: Reverb
      reverb_send_ += enc_inc;
      if (reverb_send_ < 0.0f)
        reverb_send_ = 0.0f;
      else if (reverb_send_ > 1.0f)
        reverb_send_ = 1.0f;

      // Top: Delay
      delay_send_ = knob_delay_.Process(k_top);

      // Bot: Mix/Drive
      float mix = knob_mix_.Process(k_bot);
      osc_mix_l_ = mix;
      osc_mix_r_ = mix;
      filter_.SetDrive(mix * 0.5f);
    }

    for (int i = 0; i < 7; i++) {
      float f = freq_;
      if (i > 0) {
        float offset = (float)(i - 3) * detune_ * freq_ * 0.05f;
        f += offset;
      }
      oscs_[i].SetFreq(f);
    }
  }

  void SetFreq(float f) override { freq_ = f; }
  float GetReverbAmount() override { return reverb_send_; }
  float GetDelayAmount() override { return delay_send_; }

private:
  Oscillator oscs_[7];
  Svf filter_;
  float freq_;
  float detune_ = 0.01f;
  float spread_ = 1.0f;
  float osc_mix_l_ = 1.0f;
  float osc_mix_r_ = 1.0f;
  float reverb_send_ = 0.2f;
  float delay_send_ = 0.0f;
  int filter_mode_ = 0;

  SoftKnob knob_spread_;
  SoftKnob knob_cutoff_;
  SoftKnob knob_delay_;
  SoftKnob knob_mix_;
};
