#pragma once
#include "IEngine.h"

class ModeSwarm : public IEngine {
public:
  void Init(float sample_rate) override {
    for (int i = 0; i < 7; i++) {
      oscs_[i].Init(sample_rate);
    }
    filter_.Init(sample_rate);
    filter_.SetRes(0.2f);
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
        (filter_mode_ == 0)
            ? filter_.Low()
            : ((filter_mode_ == 1) ? filter_.Band() : filter_.High());

    filter_.Process(sig_r);
    float f_out_r =
        (filter_mode_ == 0)
            ? filter_.Low()
            : ((filter_mode_ == 1) ? filter_.Band() : filter_.High());

    *out_l = f_out_l;
    *out_r = f_out_r;
  }

  void UpdateControls(float k1, float k2, float k3, int s1, int s2,
                      bool secondary) override {
    filter_mode_ = s2;

    int waveforms[] = {Oscillator::WAVE_SAW, Oscillator::WAVE_SQUARE,
                       Oscillator::WAVE_TRI};
    for (int i = 0; i < 7; i++)
      oscs_[i].SetWaveform(waveforms[s1]);

    if (!secondary) {
      // CAPA NORMAL
      detune_ = k1 * 0.5f; // Top: Detune
      spread_ = k2;        // Mid: Stereo Spread
      filter_.SetFreq(fmap(k3, 20.0f, 12000.0f, Mapping::LOG)); // Bot: CUTOFF
    } else {
      // CAPA SECUNDARIA
      osc_mix_l_ = k1;            // Top: Balance / FX
      filter_.SetRes(k2 * 0.95f); // Mid: RESONANCE
      filter_.SetDrive(k3);       // Bot: DRIVE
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

private:
  Oscillator oscs_[7];
  Svf filter_;
  float freq_;
  float detune_ = 0.01f;
  float spread_ = 1.0f;
  float osc_mix_l_ = 1.0f;
  float osc_mix_r_ = 1.0f;
  int filter_mode_ = 0;
};
