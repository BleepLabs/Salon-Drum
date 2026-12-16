void oled_update() {

  if (current_time - prev_time[2] > 25 * 1000 && 1) {
    prev_time[2] = current_time;
    cuu = micros();

    display.clearDisplay();
    display.setTextColor(SH110X_WHITE);
    //display.drawRect(0, 0, 128, 64, 1);
    // display.drawLine(64, 0, 64, 64, 1);


    if (millis() - displaying_timer > 4000 && displaying_timer > 0) {
      displaying_timer = 0;
      displaying = -1;
    }




    display.setTextSize(1);
    display.setCursor(0, 0);
    if (crashes > 0) {
      display.print(crashes);
    }

    if (midi_clk_mode > 0) {
      display.setTextSize(2);
      display.setCursor(19, 1);
      //display.println("MIDI CLK");
      //display.print(midi_mult);
    }

    if (midi_clk_mode == 0) {

      if (displaying == -1 && info == 0) {

        if (seq_len_adj == 0) {

          if (playing == 1) {
            // display.fillRect(2 + (click_note * 8), 2, 6, 6, 1);
            u8g2font.setFont(u8g2_font_7x13_t_symbols);
            u8g2font.setCursor(4 + (click_note * 8), 10);
            u8g2font.print("♦");
            //
          }
          u8g2font.setFont(u8g2_font_9x15_tr);
          u8g2font.setCursor(30, 12);
          u8g2font.print("BPM ");
          u8g2font.print(bpm);
          u8g2font.setFont(u8g2_font_7x13_tr);
          u8g2font.setCursor(0, 28);
          u8g2font.print("SEQ# ");
          u8g2font.print(seq_sel + 1);
          u8g2font.print("   LENGTH ");
          u8g2font.print(seq_len);
        }

        // if (fx_mode == 1 && sound_sel != 7) {
        //   u8g2font.setCursor(1, 60);
        //   u8g2font.print("DELAY sync  ");
        //   u8g2font.print(ddivs[ddsel]);
        // }

        if (sound_sel == 7) {
          u8g2font.setCursor(16, 28+16+4);
          u8g2font.print("Set BASS note");
          u8g2font.setCursor(16, 28+16+16+4);
          u8g2font.print("with EDIT: ");
          u8g2font.print(note_names[enc_freq]);
          info = 2;
        }

        if (seq_len_adj == 1) {
          if (sound_sel == 7) {
            sound_sel = 0;
          }
          u8g2font.setFont(u8g2_font_7x13_tr);
          u8g2font.setCursor(0, 12);
          u8g2font.print("Change seq length ");
          u8g2font.setCursor(0, 12 + 15);
          u8g2font.print("with edit knob");
          u8g2font.setCursor(110, 62);
          u8g2font.setFont(u8g2_font_9x15_tr);
          u8g2font.print(seq_len);
        }

        if (seq_len_adj == 1 || page_amt > 1) {

          for (byte p = 0; p < page_amt; p++) {
            display.drawRect(32 + (p * 16), 50, 17, 10, 1);
            for (byte step = 0; step < 16; step++) {
              byte dot = seqs[seq_sel][sound_sel][(p * 16 * 12) + (step * 12)];
              display.drawPixel(32 + (p * 16) + 1 + step, 55, dot);
            }
            if (p == page_sel) {
              display.drawRect(31 + (p * 16), 49, 19, 12, 1);
              display.drawRect(30 + (p * 16), 48, 21, 14, 1);

              // u8g2font.setFont(u8g2_font_7x13_t_symbols);
              // u8g2font.setCursor(3 + 32 + (p * 16), 43);
              // u8g2font.print("⇓");
            }
          }
          display.drawFastVLine(32 + main_clock_step, 48, 17, 1);
          display.drawFastVLine(32 + seq_len + 1, 48, 17, 1);
          display.drawFastVLine(32 + seq_len + 2, 48, 17, 1);
        }

        if (rawButts[buttorder[18]] == 0) {
          if (page_amt == 1) {
            u8g2font.setFont(u8g2_font_7x13_tr);
            u8g2font.setCursor(20, 28 + 16);
            u8g2font.println("Only 1 page");
          }
        }
      }


      if (displaying == -2) {

        info = 1;
        display.drawFastHLine(0, 14, 127, 1);
        u8g2font.setFont(u8g2_font_7x13_tr);
        u8g2font.setCursor(1, 12);
        u8g2font.print("Sequence #");
        u8g2font.print(seq_sel + 1);
        u8g2font.setCursor(1, 55 - 16 - 14);
        u8g2font.print("Press button to");
        u8g2font.setCursor(1, 55 - 16);
        u8g2font.print("select sequence.");
        u8g2font.setCursor(1, 55);
        u8g2font.print("SEQ select exits.");


        seq_len_adj = 0;
      }

      if (displaying == 1) {
        int px, py, cx, cy;

        int ms_per_pix = 10;
        rise_time = pot_var[21] / ms_per_pix;
        decay_time = pot_var[31] / ms_per_pix;

        int xcnt = 0;
        float pitch_decay_time = pot_var[32] / ms_per_pix;

        for (float ycnt = 0; ycnt < 129; ycnt += 63 / pitch_decay_time) {
          float fy = fscale(ycnt, 63, pot_var[11] / -1.5);

          if (xcnt == 0) {
            px = 0;
            py = 32;
            cx = constrain(xcnt, 0, 127);
            cy = (constrain(fy, 0, 63) * .5) + 32;

          } else {
            px = cx;
            py = cy;

            cx = constrain(xcnt, 0, 127);
            cy = (constrain(fy, 0, 63) * .5) + 32;
          }
          display.drawLine(px, py, cx, cy, 1);


          if (fy > 63) {
            break;
          }
          xcnt++;
        }

        for (float j = 0; j < 127; j += 2) {
          display.drawFastVLine(j, 0, 64, 0);
          // display.drawFastHLine(0, j, 128, 0);
        }



        u8g2font.setFont(u8g2_font_7x13_tr);
        u8g2font.setCursor(0, 14);
        u8g2font.print("KICK ");
        u8g2font.setFont(u8g2_font_6x13_tr);
        u8g2font.print(pot_var_names[this_pot_changed - 1]);
        u8g2font.setCursor(0, 28);
        u8g2font.print(pot_var[this_pot_changed]);
        u8g2font.print(" ");
        u8g2font.print(pot_var_unit[this_pot_changed - 1]);

        xcnt = 0;
        if (rise_time > 1) {
          for (float ycnt = 0; ycnt < 129; ycnt += 63 / rise_time) {
            float fy = fscale(ycnt, 63, pot_var[11] / 1.5);

            if (xcnt == 0) {
              px = 0;
              py = 64;
              cx = constrain(xcnt, 0, 127);
              cy = 63 - ((constrain(fy, 0, 63)) / 2);
            } else {
              px = cx;
              py = cy;
              cx = constrain(xcnt, 0, 127);
              cy = 63 - ((constrain(fy, 0, 63)) / 2);
            }
            display.drawLine(px, py, cx, cy, 1);

            if (fy > 63) {
              break;
            }
            xcnt++;
          }
        }
        if (rise_time <= 1) {
          display.drawLine(0, 64, 0, 32, 1);
        }


        xcnt = 0;
        for (float ycnt = 0; ycnt < 129; ycnt += 63.0 / decay_time) {
          float fy = fscale(ycnt, 63, pot_var[11] / -1.5);

          if (xcnt == 0) {
            px = rise_time + 1;
            py = 32;

            cx = constrain(rise_time + 1 + xcnt, 0, 127);
            cy = (constrain(fy, 0, 63) * .5) + 32;
          } else {
            px = cx;
            py = cy;

            cx = constrain(rise_time + 1 + xcnt, 0, 127);
            cy = (constrain(fy, 0, 63) * .5) + 32;
          }

          display.drawLine(px, py, cx, cy, 1);

          if (fy > 63) {
            break;
          }
          xcnt++;
        }
      }
    }






    if (tap_tick > 0) {
      display.setTextSize(1);
      if (tap_tick == 1) {
        display.setCursor(110, 3);
        display.print("o");
      }
      if (tap_tick == 2) {
        display.setCursor(110, 7);
        display.print("o");
      }
    }
  }

  info = 0;

  if (fx_mode == 1) {

   // displaying = -1;
  }





  if (sub_step_mode == 1) {
    byte xs = 14;
    u8g2font.setFont(u8g2_font_7x13_tr);
    u8g2font.setCursor(0, xs);
    u8g2font.print("Press button:");
    u8g2font.setCursor(0, xs * 2);
    u8g2font.print("add 1/32 note");
    u8g2font.setCursor(0, 2 + xs * 3);
    u8g2font.print("Hold button:");
    u8g2font.setCursor(0, 2 + xs * 4);
    u8g2font.print("Edit all substep");
    seq_len_adj = 0;
  }

  if (sub_step_mode == 2) {

    displaying = -2;
    u8g2font.setFont(u8g2_font_7x13_tr);
    u8g2font.setCursor(0, 15);
    u8g2font.print("Edit knob changes");
    u8g2font.setCursor(0, 15 + 13);
    u8g2font.print("step being edited: ");
    u8g2font.setCursor(0, 15 + 13 + 13);
    u8g2font.setFont(u8g2_font_9x15_tr);
    u8g2font.print(sub_step_sel + 1);
    u8g2font.setCursor(0, 60);
    u8g2font.setFont(u8g2_font_7x13_tr);
    u8g2font.println("SUBSTEP exits");
    seq_len_adj = 0;
  }



  if (rawButts[buttorder[21]] == 0) {
    if (sound_sel == 7) {
      sound_sel = 0;
    }
    display.setCursor(0, 10);
    display.setTextSize(1);
    display.println("Hold ERASE & press");
    display.println("step to clr step");
    display.println("Hold ERASE & hold");
    display.println("SEQ & step clrs seq");
    info = 8;
    seq_len_adj = 0;
  }

  if (set_menu == 1) {
    display.clearDisplay();
    display.setTextColor(SH110X_WHITE);
    display.setCursor(0, 10);
    display.setTextSize(2);
    led_step_offset = knobApos;
    off2 = knobBpos;
    display.println(led_step_offset);
    display.println(off2);
    if (rawButts[buttorder[21]] == 0) {
      set_menu = 0;
    }
  }

  //display.setTextSize(1);
  //display.setCursor(120, 0);
  //display.println(this_pot_changed);


  display.setContrast(0);
  display.display();  //54 us
  duu = micros() - cuu;
}

void bpm_led_update() {
  if (current_time - prev_time[0] > 10 * 1000 && 1) {
    prev_time[0] = current_time;



    seq_rate = 60000000.0 / float(bpm) / 4.0 / 12.0;
    key_led_time = 60000.0 / float(bpm) / 8.0;

    //300 bpm is 4166 50 is 25000 120 is 10416
    if (bpm_chg == 1 && midi_clk_mode == 0) {
      myTimer.update(seq_rate);
      bpm_chg = 0;
      //displaying = -1;
      //Serial.println("   BPM chg");
    }

    for (int i = 16; i < 22; i++) {
      // set_hsv(led_order[i], 0, 0, 0);
      set_hsv(led_order[i + led_step_offset] + off2, 0, 0, 0);
    }

    set_hsv(led_order[sound_sel], .5, 1, .5);
    set_hsv(led_order[8], .33, .95, .8 * playing);
    set_hsv(led_order[9], 0, 0, 0);
    if (rec_mode == 1) {
      set_hsv(led_order[9], 0, 0, .7 * rec_mode);
      set_hsv(led_order[8], 0, 1, 1 * playing);
    }





    if (rawButts[buttorder[18]] == 0) {
      set_hsv(led_order[18 + led_step_offset] + off2, 0, 0, .03);
    }

    if (rawButts[buttorder[21]] == 0) {
      set_hsv(led_order[21 + led_step_offset] + off2, 0, 0, .03);
    }

    if (fx_mode == 1) {
      set_hsv(led_order[20 + led_step_offset] + off2, 0, 0, .03);
    }

    uint32_t cm = millis();
    for (int i = 0; i < 8; i++) {
      if (key_led[i] == 1) {
        set_hsv(led_order[i], 0, 0, 1);
      }
      if (key_led[i] > 1) {
        set_hsv(led_order[i], 0, 0, 1);
        if (key_led[i] > 0 && cm - key_led[i] > key_led_time) {
          key_led[i] = 0;
        }
      }
      if (key_led[i] == 0 && sound_sel != i) {
        set_hsv(led_order[i], 0, 0, 0);
      }
    }

    if (seq_sel_mode == 0) {
      for (byte j = 0; j < 16; j++) {

        set_hsv(led_order[j + led_step_offset] + off2, .6, .9, seqs[seq_sel][sound_sel][(j * 12) + (page_sel * 16 * 12)] * .05);

        if (sub_step_flag[sound_sel][j + (page_sel * 16)] > 0) {
          set_hsv(led_order[j + led_step_offset] + off2, .7, .85, .2);
        }

        if (main_clock_step == j + (page_sel * 16) && playing == 1) {
          set_hsv(led_order[j + led_step_offset] + off2, 0, 0, .06);
        }

        set_hsv(led_order[16 + led_step_offset] + off2, .75, 1, 0);
      }
    }

    if (seq_len_adj == 1) {
      set_hsv(led_order[17 + led_step_offset] + off2, 0, 0, .03);
    }

    if (seq_sel_mode == 1) {
      for (byte j = 0; j < 16; j++) {
        set_hsv(led_order[j + led_step_offset] + off2, .75, 1, .05);
      }
      set_hsv(led_order[seq_sel + led_step_offset] + off2, .75, 0, .3);
      set_hsv(led_order[16 + led_step_offset] + off2, 0, 0, .03);
    }

    if (sub_step_mode > 0) {
      set_hsv(led_order[19 + led_step_offset] + off2, .7, .85, .2);
    }

    if (sub_step_mode == 2) {
      float bri1 = .03;
      for (byte j = 0; j < 16; j++) {
        if (j < 12) {
          set_hsv(led_order[j + led_step_offset] + off2, .7, .85, seqs[seq_sel][sound_sel][j + (sub_step_sel * 12)] * .2);
          if (j + (sub_step_sel * 12) == fine_clock) {
            set_hsv(led_order[j + led_step_offset] + off2, 0, 0, .05);
          }
        }
        if (j >= 12) {
          set_hsv(led_order[j + led_step_offset] + off2, 0, 0, .02);
        }
      }
    }

    leds.show();  //r0 g .33 b .66
  }
}