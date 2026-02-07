#pragma once
#include "IEngine.h"
#include <math.h>

class ModeWavetable : public IEngine {
public:
  void Init(float sample_rate) override {
    osc_.Init(sample_rate);
    osc_.SetWaveform(Oscillator::WAVE_SAW);
    osc2_.Init(sample_rate);
    osc2_.SetWaveform(Oscillator::WAVE_SAW);

    filter_.Init(sample_rate);
    filter_.SetRes(0.2f);
    filter_.SetDrive(0.3f); // Warmth
    filter2_.Init(sample_rate);
    filter2_.SetRes(0.2f);
    filter2_.SetDrive(0.3f); // Warmth

    freq_ = 440.0f;
    detune_offset_ = 1.0f;
    unison_detune_ = 0.0f;
    stereo_spread_ = 0.0f;
    reverb_send_ = 0.2f;
    delay_send_ = 0.0f;

    // Init Soft Knobs with safe defaults
    knob_detune_.Init(0.0f);
    knob_cutoff_.Init(0.5f); // Halfway
    knob_delay_.Init(0.0f);
    knob_spread_.Init(0.0f);
  }

  void Process(float in_l, float in_r, float *out_l, float *out_r) override {
    uint8_t wave;
    if (shape_ < 0.33f)
      wave = Oscillator::WAVE_POLYBLEP_TRI;
    else if (shape_ < 0.66f)
      wave = Oscillator::WAVE_POLYBLEP_SAW;
    else
      wave = Oscillator::WAVE_POLYBLEP_SQUARE;

    osc_.SetWaveform(wave);
    osc2_.SetWaveform(wave);

    float sig1 = osc_.Process();
    float sig2 = osc2_.Process();

    filter_.Process(sig1);
    filter2_.Process(sig2);

    float f1_out, f2_out;
    if (filter_mode_ == 1) {
      f1_out = filter_.Low();
      f2_out = filter2_.Low();
    } else if (filter_mode_ == 2) {
      f1_out = filter_.High();
      f2_out = filter2_.High();
    } else {
      f1_out = filter_.Band();
      f2_out = filter2_.Band();
    }

    float gain_edge = 0.5f + (stereo_spread_ * 0.5f);
    float gain_cross = 0.5f - (stereo_spread_ * 0.5f);

    float out_l_mix = (f1_out * gain_edge) + (f2_out * gain_cross);
    float out_r_mix = (f2_out * gain_edge) + (f1_out * gain_cross);

    // Warm Limiter / Compressor
    *out_l = tanhf(out_l_mix * 1.5f);
    *out_r = tanhf(out_r_mix * 1.5f);
  }

  void UpdateControls(float enc_inc, float k_top, float k_bot, int s1, int s2,
                      bool secondary) override {
    filter_mode_ = s2;
    float octave_map[] = {1.0f, 0.5f, 2.0f};
    if (s1 >= 0 && s1 < 3)
      detune_offset_ = octave_map[s1];
    else
      detune_offset_ = 1.0f;

    if (!secondary) {
      // Unlatch Secondary
      knob_delay_.Unlatch();
      knob_spread_.Unlatch();

      // Encoder: Shape (Relative Accumulation)
      shape_ += enc_inc;
      if (shape_ < 0.0f)
        shape_ = 0.0f;
      else if (shape_ > 1.0f)
        shape_ = 1.0f;

      float raw_det = knob_detune_.Process(k_top);
      unison_detune_ = raw_det * raw_det * 0.05f;

      float raw_cut = knob_cutoff_.Process(k_bot);
      float cut = fmap(raw_cut, 20.0f, 12000.0f, Mapping::LOG);
      filter_.SetFreq(cut);
      filter2_.SetFreq(cut);
    } else {
      // Unlatch Primary
      knob_detune_.Unlatch();
      knob_cutoff_.Unlatch();

      // Encoder: Reverb (Relative Accumulation)
      reverb_send_ += enc_inc;
      if (reverb_send_ < 0.0f)
        reverb_send_ = 0.0f;
      else if (reverb_send_ > 1.0f)
        reverb_send_ = 1.0f;

      delay_send_ = knob_delay_.Process(k_top);
      stereo_spread_ = knob_spread_.Process(k_bot);

      filter_.SetRes(0.2f);
      filter2_.SetRes(0.2f);
    }

    osc_.SetFreq(freq_ * detune_offset_);
    osc2_.SetFreq(freq_ * detune_offset_ * (1.0f + unison_detune_));
  }

  float GetReverbAmount() override { return reverb_send_; }
  float GetDelayAmount() override { return delay_send_; }

  void SetFreq(float f) override {
    freq_ = f;
    osc_.SetFreq(freq_ * detune_offset_);
    osc2_.SetFreq(freq_ * detune_offset_ * (1.0f + unison_detune_));
  }

private:
  // Using inherited SoftKnob from IEngine
  SoftKnob knob_detune_;
  SoftKnob knob_cutoff_;
  SoftKnob knob_delay_;
  SoftKnob knob_spread_;

  Oscillator osc_;
  Oscillator osc2_;
  Svf filter_;
  Svf filter2_;
  float freq_;
  float shape_;
  float pw_ = 0.5f;
  float detune_offset_ = 1.0f;
  float unison_detune_ = 0.0f;
  float stereo_spread_ = 0.0f;
  float reverb_send_ = 0.2f;
  float delay_send_ = 0.0f;
  int filter_mode_ = 0;
};
