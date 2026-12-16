//setup and loop


#include "core_pins.h"
#include "usb_serial.h"

void setup() {
  Serial.begin(115200);
  // delay(200);
  // while (!Serial)
  //   ;
  // delay(200);

  if (CrashReport) {
    Serial.print(CrashReport);
    crashes++;
  }
  AudioNoInterrupts();

  MIDI.begin(MIDI_CHANNEL_OMNI);
  MIDI.turnThruOff();

  // setI2SFreq(96000);


  pinMode(41, OUTPUT);

  pinMode(out_Latch_pin, OUTPUT);
  pinMode(outClockPin, OUTPUT);
  pinMode(outDataPin, OUTPUT);
  pinMode(analogPin, INPUT_DISABLE);

  pinMode(inLatchpin, OUTPUT);
  pinMode(inClockPin, OUTPUT);
  pinMode(inDataPin, INPUT_PULLUP);

  pinMode(synco, OUTPUT);
  pinMode(synci, INPUT_PULLUP);
  pinMode(to1, OUTPUT);
  pinMode(to2, OUTPUT);
  pinMode(to3, OUTPUT);
  pinMode(to4, OUTPUT);
  pinMode(ti1, INPUT_PULLUP);
  pinMode(ti2, INPUT_PULLUP);
  pinMode(ti3, INPUT_PULLUP);
  pinMode(ti4, INPUT_PULLUP);
  pinMode(encb_a, INPUT_PULLUP);
  pinMode(encb_b, INPUT_PULLUP);
  pinMode(encb_s, INPUT_PULLUP);
  pinMode(enca_a, INPUT_PULLUP);
  pinMode(enca_b, INPUT_PULLUP);
  pinMode(enca_s, INPUT_PULLUP);

  adc->adc0->setAveraging(8);
  adc->adc0->setResolution(12);
  adc->adc0->setConversionSpeed(ADC_CONVERSION_SPEED::MED_SPEED);
  adc->adc0->setSamplingSpeed(ADC_SAMPLING_SPEED::HIGH_SPEED);

  AudioMemory(50);

  sgtl5000_1.enable();                         //Turn the adapter board on
  sgtl5000_1.inputSelect(AUDIO_INPUT_LINEIN);  //Tell it what input we want to use. Not necessary is you're not using the ins
  sgtl5000_1.lineInLevel(10);                  //The volume of the input. 0-15 with 15 bing more amplifications
  sgtl5000_1.volume(0.75);
  sgtl5000_1.lineOutLevel(18);  //11-32, the smaller the louder. 21 is about 2 Volts peak to peak


  pink1.amplitude(.9);

  snare_wave_1.begin(1, 55, WAVEFORM_BANDLIMIT_SQUARE);
  snare_wave_1.frequencyModulation(8);
  snare_FM_env.lutSelect(lut);
  snare_wave_AM_env.lutSelect(lut);
  snare_dc.amplitude(1);
  snare_wave_AM_env.lutSelect(lut);
  snare_noise_AM_env.lutSelect(lut);
  snare_mixer_1.gain(0, 0);
  snare_mixer_1.gain(1, 0);
  snare_mixer_1.gain(2, 0);
  snare_mixer_1.gain(3, 0);

  snare_wave_LP.frequency(1000.0);
  snare_wave_LP.octaveControl(0);
  snare_wave_LP.resonance(0);

  kick_wave_1.begin(1, 55, WAVEFORM_SINE);  //WAVEFORM_BANDLIMIT_SAWTOOTH_REVERSE
  kick_dc.amplitude(1);
  kick_FM_env.lutSelect(lut);
  kick_AM_env.lutSelect(lut);
  // kick_mix_1.gain(0, 0);
  // kick_mix_1.gain(1, 0);
  // kick_mix_1.gain(2, 0);
  // kick_mix_1.gain(3, 0);
  // kick_mix_2.gain(0, 0);
  // kick_mix_2.gain(1, 0);
  // kick_mix_2.gain(2, 0);
  // kick_mix_2.gain(3, 0);
  kick_shaper_1.begin(shape1, slen);

  hat_waveform1.begin(.5, 261, WAVEFORM_BANDLIMIT_SQUARE);
  hat_waveform2.begin(.55, 240, WAVEFORM_BANDLIMIT_SQUARE);
  hat_waveform3.begin(.6, 219, WAVEFORM_BANDLIMIT_SQUARE);
  hat_waveform4.begin(.65, 180, WAVEFORM_BANDLIMIT_SQUARE);
  hat_waveform5.begin(.7, 150, WAVEFORM_BANDLIMIT_SQUARE);
  hat_waveform6.begin(.75, 123, WAVEFORM_BANDLIMIT_SQUARE);
  hat_waveform7.begin(0, 261, WAVEFORM_BANDLIMIT_SQUARE);
  hat_waveform8.begin(0, 261, WAVEFORM_BANDLIMIT_SQUARE);

  hat_wave_submix_1.gain(0, .25);
  hat_wave_submix_1.gain(1, .25);
  hat_wave_submix_1.gain(2, .25);
  hat_wave_submix_1.gain(3, .25);

  hat_wave_submix_2.gain(0, .25);
  hat_wave_submix_2.gain(1, .25);
  hat_wave_submix_2.gain(2, .25);
  hat_wave_submix_2.gain(3, .25);

  hat_wave_mix_1.gain(0, .5);
  hat_wave_mix_1.gain(1, .5);

  hat_wave_AM_env1.lutSelect(lut);
  hat_wave_AM_env2.lutSelect(lut);

  hat_noise_AM_env1.lutSelect(lut);
  hat_noise_AM_env2.lutSelect(lut);

  tom_FM_env1.lutSelect(lut);
  tom_AM_env1.lutSelect(lut);
  tom_FM_env2.lutSelect(lut);
  tom_AM_env2.lutSelect(lut);

  zap_wave1.begin(1, 55, WAVEFORM_SINE);
  zap_wave2.begin(1, 55, WAVEFORM_SINE);
  zap_dc.amplitude(1);
  zap_FM_env1.lutSelect(lut);
  zap_AM_env1.lutSelect(lut);

  tom_wave_1.begin(1, 55, WAVEFORM_SINE);
  tom_wave_2.begin(1, 55, WAVEFORM_SINE);
  tom_dc.amplitude(1);

  click_wave.begin(1, 880, WAVEFORM_SINE);

  click_AM_env.attack(5);
  click_AM_env.decay(100);
  click_AM_env.shape(-.2);

  bass_wave1.begin(1, 55, WAVEFORM_BANDLIMIT_SQUARE);
  bass_wave2.begin(1, 55, WAVEFORM_BANDLIMIT_SQUARE);
  bass_wave_mix.gain(0, .4);
  bass_wave_mix.gain(1, .4);
  bass_AM_env.lutSelect(lut);
  bass_dc.amplitude(1);

  mixerA.gain(0, 1);
  mixerA.gain(1, 1);
  mixerA.gain(2, 1);
  mixerA.gain(3, 1);

  mixerB.gain(0, 1);
  mixerB.gain(1, 1);
  mixerB.gain(2, 1);
  mixerB.gain(3, 1);

  mixerF.gain(0, .5);
  mixerF.gain(1, .5);
  mixerF.gain(2, 1);
  mixerF.gain(3, 0);

  // reverb1.roomsize(.5);
  // reverb1.damping(.5);

  // reverb_mixer.gain(0, .7);
  // reverb_mixer.gain(1, 0);

  delay_mixer.gain(0, 0);
  delay_mixer.gain(1, 0);

  delay1.begin(tape_delay_bank, DELAY_SIZE, 0, 0, 2);



  leds.begin();
  for (int i = 0; i < leds.numPixels(); i++) {
    leds.setPixelColor(i, 0, 0, 0);
  }
  leds.show();

  display.begin(0, true);
  display.setRotation(rotty);
  u8g2font.begin(display);
  display.clearDisplay();
  display.display();

  knobB.write(12);

  bass_freq = chromatic[12];
  bass_wave1.frequency(bass_freq);
  bass_wave2.frequency(bass_freq);
  knobA.write(bpm * 2);
  seq_rate = 60000000.0 / float(bpm) / 4.0 / 12.0;
  myTimer.begin(seq_clk, seq_rate);
  myTimer.priority(16);
  displaying = -1;
  AudioInterrupts();


}  //////////////////setup



void loop() {
  bigp = current_time;
  current_time = micros();
  delto = current_time - bigp;
  oled_update();
  bpm_led_update();
  printer();

  if (midi_clk_mode == 2) {
    myTimer.update(250);
    midi_clk_mode = 1;
    knobBpos = 4;
    knobB.write(4 * 4);
    Serial.println("timer midi");
  }

  if (midi_clk_mode == 3) {
    myTimer.update(25000 / 2);
    Serial.println("timer midi OFF");
    midi_clk_mode = 0;
    bpm_chg = 1;
  }

  if (umidi_rec && 0) {
    Serial.println(String() + um_channel + " = " + um_type + " - " + um_d1 + " " + um_d2);
    midi_rec = 0;
  }



  if (current_time - prev_time[1] > 100) {  //under 100 and its wobbly
    digitalWrite(synco, 0);
    prev_time[1] = current_time;
    cu[0] = micros();

    for (byte j = 0; j < 4; j++) {
      prev_trig_in[j] = trig_in[j];
      trig_in[j] = digitalRead(trig_in_pins[j]);
      if (prev_trig_in[j] != trig_in[j]) {
        donk(trig_in_sel[trig_in_sel[j]], 0);
      }
      if (j < 3) {
        if (trig_out_bank[j] > 0) {
          digitalWrite(trig_out_pins[j], 0);
        }
        if (millis() - trig_out_bank[j] > 10) {
          digitalWrite(trig_out_pins[j], 1);
          trig_out_bank[j] = 0;
        }
      }
    }

    digitalWrite(trig_out_pins[3], !bass_gate_out);
    prev_bpm_enc = bpm_enc;
    knobApos = knobA.read();

    if (set_menu == 0) {
      bpm_enc = knobApos / 2;
      if (bpm_enc <= 50) {
        knobA.write(50 * 2);
        bpm_enc = 50;
      }
      if (bpm_enc >= 300) {
        knobA.write(300 * 2);
        bpm_enc = 300;
      }
      if (digitalRead(encb_s) == 0) {
        knobA.write(120 * 2);
        bpm_enc = 120;
      }
    }
    prev_knobBpos = knobBpos;
    knobBpos = knobB.read() / 4;
    prev_bpm = bpm;

    if (prev_knobBpos != knobBpos && displaying < 0) {
      //   displaying = -1;
    }

    if (midi_clk_mode > 0) {
      if (knobBpos > 8) {
        knobBpos = 8;
        knobB.write(7 * 4);
      }
      if (knobBpos < 0) {
        knobBpos = 0;
        knobB.write(0);
      }
      midi_mult = midi_mults_bank[knobBpos];
    }

    if (prev_bpm_enc != bpm_enc) {
      bpm = bpm_enc;
      bpm_chg = 1;
    }

    if (tap_calc > 2) {
      bpm = tap_bpm;
      bpm_chg = 1;
    }
    readButtons();

    if (fell[buttorder[16]]) {
      if (displaying == -2) {
        displaying = -1;
        seq_sel_mode = 0;
      } else {
        displaying = -2;
        seq_sel_mode = 1;
      }
    }

    //record
    for (byte j = 0; j < 7; j++) {
      if (rec_mode == 1 && fell[keyorder[j]]) {
        int quant_step = (quant_fine / 12) + 1;
        if (quant_step > seq_len) {
          quant_step -= seq_len;
        }

        seqs[seq_sel][j][quant_step * 12] = 1;
      }
    }

    //step input
    for (byte j = 0; j < 16; j++) {

      if (seq_sel_mode == 0) {
        if (sound_sel < 7) {
          if (sub_step_mode == 2 && sub_step_sel > -1) {
            if (j < 12) {
              if (fell[buttorder[j]]) {
                seqs[seq_sel][sound_sel][(sub_step_sel * 12) + j] = !seqs[seq_sel][sound_sel][(sub_step_sel * 12) + j];
              }
            }
          }

          if (sub_step_mode == 0 && rawButts[buttorder[17]] == 1) {
            if (fell[buttorder[j]]) {
              seqs[seq_sel][sound_sel][(j * 12) + (page_sel * 16 * 12)] = !seqs[seq_sel][sound_sel][(j * 12) + (page_sel * 16 * 12)];
            }
          }

          if (fell[buttorder[j]] && erase_mode == 1) {
            for (byte h = 0; h < 12; h++) {
              seqs[seq_sel][sound_sel][(j * 12) + h] = 0;
            }
          }
        }
      }
      if (sound_sel == 7) {

        enc_freq = knobBpos;
        if (enc_freq < 0) {
          enc_freq = 0;
          knobB.write(0);
        }
        if (enc_freq > 36) {
          enc_freq = 36;
          knobB.write(36 * 4);
        }

        if (sub_step_mode == 0 && rawButts[buttorder[17]] == 1) {
          if (fell[buttorder[j]]) {
            int loc = (j * 12) + (page_sel * 16 * 12);
            int thisnow = seqs[seq_sel][sound_sel][loc];
            seqs[seq_sel][sound_sel][loc] = !thisnow;
            freqs[seq_sel][loc] = enc_freq;
            // Serial.print(loc);
            // Serial.print(" ");
            // Serial.println(freqs[seq_sel][loc]);
          }
        }
      }
    }

    //substep
    if (fell[buttorder[19]]) {
      if (sub_step_mode == 0) {
        sub_step_mode = 1;
        displaying = -4;
      } else if (sub_step_mode > 0) {
        sub_step_mode = 0;
        displaying = -1;
      }
    }

    if (sub_step_mode == 1) {
      displaying = -4;

      for (byte j = 0; j < 16; j++) {
        if (fell[buttorder[j]]) {
          buttime[j] = millis();
        }

        if (rose[buttorder[j]] && millis() - buttime[j] < 1200) {
          //seqs[seq_sel][sound_sel][(sub_step_sel * 12) + j]
          int huh = seqs[seq_sel][sound_sel][(j * 12) + 5];
          seqs[seq_sel][sound_sel][(j * 12) + 5] = !huh;
          buttime[j] = 0;
        }

        if (millis() - buttime[j] > 600 && buttime[j] > 0) {
          sub_step_sel = j;
          sub_step_mode = 2;
          buttime[j] = 0;
          knobB.write(sub_step_sel * 4);
        }
      }
    }

    if (sub_step_mode == 2) {
      displaying = -4;

      if (knobBpos < 0) {
        knobBpos = 0;
        knobB.write(0);
      }
      if (knobBpos > seq_len - 1) {
        knobBpos = seq_len - 1;
        knobB.write((seq_len - 1) * 4);
      }

      sub_step_sel = knobBpos;
    }


    byte ssa = 0;
    for (int sd = 0; sd < 10; sd++) {
      byte rough = 0;

      for (int j = 0; j < 16 * 12; j++) {
        if (j % 12 == 0 && j > 1) {
          rough++;
          ssa = 0;
        }
        if (seqs[seq_sel][sd][j] == 1 && j % 12 != 0) {
          ssa++;
        }
        sub_step_flag[sd][rough] = ssa;
      }
    }


    //seq sel
    if (seq_sel_mode == 1) {
      for (byte j = 0; j < 16; j++) {
        if (fell[buttorder[j]]) {
          seq_sel = j;
        }
      }
    }




    //erase
    erase_mode = 0;
    if (rawButts[buttorder[21]] == 0) {
      erase_mode = 1;
      for (byte j = 0; j < 16; j++) {
        if (fell[buttorder[j]] && seq_sel_mode == 1) {
          for (int j = 0; j < 16 * 12; j++) {
            for (byte i = 0; i < 10; i++) {
              seqs[seq_sel][i][j] = 0;
            }
          }
        }
      }
      if (digitalRead(enca_s) == 0) {
        set_menu = 1;
        bpm_enc = 120;
        knobA.write(0);
        knobB.write(0);
      }
    }

    if (fell[buttorder[18]]) {  //page
      page_sel++;
      if (page_sel > page_amt - 1) {
        page_sel = 0;
      }
    }

    if (fell[buttorder[20]]) {
      fx_mode = !fx_mode;
      if (sound_sel == 7) {
        sound_sel = 0;
      }
    }

    //seq_len
    if (fell[buttorder[17]]) {
      seq_len_adj = !seq_len_adj;
      if (seq_len_adj == 1) {
        prev_seq_len = seq_len;
        knobB.write(0);
      }
      if (seq_len_adj == 0) {
        //displaying = -1;
      }
    }
    if (seq_len_adj == 1) {
      //displaying = -3;
      seq_len = (knobBpos) + prev_seq_len;
    }

    if (seq_len < 4) {
      seq_len = 4;
    }
    if (seq_len > 64) {
      seq_len = 64;
    }
    if (seq_len <= 16) {
      page_amt = 1;
    }
    if (seq_len > 16) {
      page_amt = 2;
    }
    if (seq_len > 32) {
      page_amt = 3;
    }
    if (seq_len > 48) {
      page_amt = 4;
    }


    if (fell[keyorder[0]] == 1) {
      donk(0, 1);
      sound_sel = 0;
      //displaying = 1;
    }

    if (fell[keyorder[1]] == 1) {
      donk(1, 1);
      sound_sel = 1;
    }

    if (fell[keyorder[2]] == 1) {
      donk(2, 1);
      sound_sel = 2;
    }


    if (fell[keyorder[3]] == 1) {
      donk(3, 1);
      sound_sel = 3;
    }

    if (fell[keyorder[4]] == 1) {
      donk(4, 1);
      sound_sel = 4;
    }

    if (fell[keyorder[5]] == 1) {
      donk(5, 1);
      sound_sel = 5;
    }


    if (fell[keyorder[6]] == 1) {
      donk(6, 1);
      sound_sel = 6;
    }




    //

    //Serial.println(bass_freq);


    if (fell[keyorder[7]] == 1) {
      bass_freq = chromatic[enc_freq];
      if (first_bass == 1) {
        knobB.write(3 * 4);
        bass_freq = chromatic[3];
        first_bass = 0;
      }
      bass_wave1.frequency(bass_freq);
      bass_wave2.frequency(bass_freq);
      bass_CUT_env1.noteOn();
      bass_AM_env.noteOn();
      bass_gate_out = 1;
      sound_sel = 7;
    }

    if (rose[keyorder[7]] == 1) {
      bass_CUT_env1.noteOff();
      bass_AM_env.noteOff();
      bass_gate_out = 0;
    }
    if (fell[keyorder[8]] == 1) {
      displaying = -1;
      playing = !playing;
      if (playing == 0) {
        rec_mode = 0;
        bass_CUT_env1.noteOff();
        bass_AM_env.noteOff();
        bass_gate_out = 0;
      }
    }

    if (fell[keyorder[9]] == 1) {
      displaying = -1;
      rec_mode = !rec_mode;
      if (rec_mode == 1) {
        playing = 1;
      }
    }
    //seq_rate = 60000000.0 / float(bpm) / 4.0 / 12.0;
    if (fell[keyorder[10]] == 1) {
      tap_tick++;
      if (tap_tick > 2) {
        tap_tick = 1;
      }
      tap_bank[tap_count] = micros();
      prev_tap_count = tap_count;
      tap_count++;
      if (tap_count > 3) {
        tap_count = 0;
        tap_calc++;
      }
    }
    if (micros() - tap_bank[prev_tap_count] > 3000 * 1000) {
      tap_count = 0;
      tap_calc = 0;
      tap_tick = 0;
    }
    if (tap_calc >= 1) {
      tap_time = 0;
      for (int i = 3; i > 1; i--) {
        tap_time += tap_bank[i] - tap_bank[i - 1];
      }
      tap_time = abs(tap_time) / 4;
      tap_bpm = 60000.0 / float(tap_time / 1000) / 2;
      tap_calc++;
    }



    int raw1 = adc->adc0->analogRead(analogPin);

    if (diff_count > diff_count_max) {
      diff_count = 0;
      for (int j = 0; j < 50; j++) {
        diff_acc[j] = 0;
        compare_sample[j] = pots[j];
      }
    }


    if (pot_loc < 40) {
      pots[pot_loc] = smooth(pot_loc, raw1 * .25);
      int d1 = abs(pots[pot_loc] - compare_sample[pot_loc]);
      diff_acc[pot_loc] += d1;

      if (diff_acc[pot_loc] > pot_diff_amt && 0) {
        diff_acc[pot_loc] = 0;
        this_pot_changed = potorder_rev[pot_loc] + 1;
        displaying = pot_display[this_pot_changed - 1];
        displaying_timer = millis();
      }

    } else {
      pots[pot_loc] = raw1 * .5;
      cv1 = pots[40];
      cv2 = pots[41];
    }


    read_count++;
    if (read_count > 41) {
      read_count = 0;
      diff_count++;
    }
    potmux = pm_bank[read_count];
    muxmux = mm_bank[read_count];

    pot_loc = read_count;

    adout = (potmux << 4) | muxmux;
    digitalWrite(out_Latch_pin, LOW);
    shiftOut(outDataPin, outClockPin, MSBFIRST, adout);
    digitalWrite(out_Latch_pin, HIGH);

    update_sounds();
    digitalWrite(synco, 1);
  }
}
