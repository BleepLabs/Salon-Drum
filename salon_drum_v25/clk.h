
void seq_clk() {
  umidi_rec = 0;
  if (usbMIDI.read() || MIDI.read()) {
    umidi_rec = 1;
    um_type = usbMIDI.getType();
    um_note = usbMIDI.getData1();
    um_velocity = usbMIDI.getData2();
    um_channel = usbMIDI.getChannel();

    switch (um_type) {
      case 248:
        rtc++;
        break;

      case 250:

        midi_clk_mode = 2;
        playing = 1;
        rtc = 0;
        break;

      case 252:
        if (midi_clk_mode > 0) {
          midi_clk_mode = 0;
          playing = 0;
          rtc = 0;
        }
        break;

      default:
        um_d1 = usbMIDI.getData1();
        um_d2 = usbMIDI.getData2();
        break;
    }
  }

  //click
  if (playing == 1 && prev_main_clock_step != main_clock_step) {  

    if (main_clock_step % 2 == 0) {
      click_note = !click_note;
      if (click_note == 0) {
        click_wave.frequency(523.25);
      }
      if (click_note == 1) {
        click_wave.frequency(523.25 * 2.0);
      }
      if (main_clock_step == 0) {
        click_wave.frequency(523.25 * 4.0);
      }
      if (rec_mode == 1) {
        click_AM_env.trigger();
      }
    }
  }

  //synco

  if (playing == 0) {
    main_clock_step = 0;
    fine_clock = 0;
    //digitalWrite(synco, 1);
  }

  if (playing == 1) {

    if ((fine_clock % 2) == 0) {
      // digitalWrite(synco, 0);
    } else {
      //digitalWrite(synco, 1);
    }

    if (prev_fine_clock != fine_clock) {
      for (byte j = 0; j < 7; j++) {
        if (seqs[seq_sel][j][fine_clock] == 1) {
          donk(j, 1);
        }
      }

      if (seqs[seq_sel][7][main_clock_step * 12] == 1) {
        // set bass freq when hitting button or jsut give up on bass
        key_led[7] = 1;
        if (bass_toggle == 0) {
          bass_freq = chromatic[freqs[seq_sel][main_clock_step * 12]];

          bass_wave1.frequency(bass_freq);
          bass_wave2.frequency(bass_freq * .501);
          bass_CUT_env1.noteOn();
          bass_AM_env.noteOn();
          bass_toggle = 1;
          bass_gate_out = 1;
        }
      }

      if (seqs[seq_sel][7][prev_main_clock_step * 12] == 0) {
        if (bass_toggle == 1) {
          key_led[7] = 0;
          bass_CUT_env1.noteOff();
          bass_AM_env.noteOff();
          bass_toggle = 0;
          bass_gate_out = 0;
        }
      }
    }
  }


  if (playing == 1 && midi_clk_mode == 0) {
    prev_fine_clock = fine_clock;

    fine_clock++;
    if (fine_clock > (seq_len * 12) - 1) {
      fine_clock = 0;
      //main_clock_step = 0;
    }
    prev_main_clock_step = main_clock_step;
    main_clock_step = fine_clock / 12;
    // Serial.print(fine_clock);
    // Serial.print(" ");
    // Serial.println(main_clock_step);
    quant_fine = (fine_clock - 4);
    if (quant_fine < 0) {
      quant_fine += (seq_len * 12) - 1;
    }
  }


  if (midi_clk_mode == 1) {
    prev_fine_clock = fine_clock;

    fine_clock = rtc;
    if (fine_clock > (seq_len * 12) - 1) {
      fine_clock = 0;
      rtc = 0;
      mmff = 0;
      //Serial.println(" rrrrr");
      //main_clock_step = 0;
    }
    prev_main_clock_step = main_clock_step;
    main_clock_step = fine_clock / 12;
    // Serial.print(fine_clock);
    // Serial.print(" ");
    // Serial.println(main_clock_step);
  }
  //digitalWrite(synco, 0);
}
