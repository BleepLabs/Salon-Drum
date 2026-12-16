void printer() {


  if (current_time - prev_time[3] > 50 * 1000 && 1) {
    prev_time[3] = current_time;
    byte ref1 = 0;

    Serial.println(enc_freq);

    if (0) {
      for (byte j = 0; j < 16; j++) {
        Serial.print(j);
        Serial.print("-");
        Serial.print(buttime[j]);
        Serial.print("  ");
      }
      Serial.println();
    }

    if (0) {

      for (byte j = 5; j < 40; j += 6) {
        Serial.print(j);
        Serial.print("-");
        Serial.print(POT(j));
        Serial.print("  ");
      }
      Serial.println();
      Serial.println();
    }

    if (0) {
      Serial.print(midi_clk_mode);
      Serial.print(" ");
      Serial.print(rtc);
      Serial.print(" ");
      Serial.print(mmff);
      Serial.print(" ");
      Serial.println(fine_clock);
    }

    if (0) {

      for (byte j = 0; j < 16; j++) {
        Serial.print(j);
        Serial.print("-");
        Serial.print(sub_step_flag[0][j]);
        Serial.print("  ");
      }
      Serial.println();
      Serial.println(sub_step_sel);
    }
    if (0) {
      for (int j = 0; j < 8 * 12; j++) {
        if (j % 12 == 0) {
          Serial.print(j / 12);
        }
        Serial.print(freqs[seq_sel][j]);
        Serial.print("");
      }
      Serial.println();
      Serial.println();
    }

    //int pl1=potorder[j];
    //int pl1 = j;
    if (0) {  //print pots
      for (byte j = 0; j < 10; j++) {
        Serial.print(j);
        Serial.print(" ");
        Serial.print(POT(j));
        Serial.print("\t");
      }
      Serial.println();
      for (byte j = 10; j < 20; j++) {
        Serial.print(j);
        Serial.print(" ");
        Serial.print(POT(j));
        Serial.print("\t");
      }
      Serial.println();
      for (byte j = 20; j < 30; j++) {
        Serial.print(j);
        Serial.print(" ");
        Serial.print(POT(j));
        Serial.print("\t");
      }
      Serial.println();
      for (byte j = 30; j < 40; j++) {
        Serial.print(j);
        Serial.print(" ");
        Serial.print(POT(j));
        Serial.print("\t");
      }
      Serial.println();
      for (byte j = 40; j < 52; j++) {
        Serial.print(j);
        Serial.print(" ");
        Serial.print(POT(j));
        Serial.print("\t");
      }
      Serial.println();
      Serial.println();
      Serial.println();
    }

    if (0) {  //diff
      for (byte j = 0; j < 10; j++) {
        Serial.print(j);
        Serial.print(" ");
        Serial.print(diff_acc[potorder[j]]);
        Serial.print("\t");
      }
      Serial.println();

      for (byte j = 10; j < 20; j++) {
        Serial.print(j);
        Serial.print(" ");
        Serial.print(diff_acc[potorder[j]]);
        Serial.print("\t");
      }
      Serial.println();
      for (byte j = 20; j < 29; j++) {
        Serial.print(j);
        Serial.print(" ");
        Serial.print(diff_acc[potorder[j]]);
        Serial.print("\t");
      }
      Serial.println();
      for (byte j = 29; j < 38; j++) {
        Serial.print(j);
        Serial.print(" ");
        Serial.print(diff_acc[potorder[j]]);
        Serial.print("\t");
      }
      Serial.println();
    }
    if (0) {  //print butts
      ref1 = 0;
      for (byte j = 0; j < 11; j++) {
        Serial.print(ref1);
        Serial.print(" ");
        if (debButts[keyorder[j]] == 0) {
          if (fell[keyorder[j]] == 1) {
            Serial.print("▼");
          } else {
            Serial.print("o");
          }
        } else {
          Serial.print("_");
        }
        Serial.print(" ");
        ref1++;
      }
      Serial.println();
      ref1 = 0;
      for (byte j = 0; j < 22; j++) {
        Serial.print(ref1);
        Serial.print(" ");
        if (rawButts[buttorder[j]] == 0) {

          Serial.print("▲");
        } else {
          Serial.print("_");
        }
        Serial.print(" ");
        ref1++;
      }
      Serial.println();
      Serial.println();
    }
  }
  if (current_time - prev_time[5] > 2000 * 1000 && 0) {
    prev_time[5] = current_time;
    if (1) {
      Serial.print(AudioProcessorUsageMax());
      Serial.print(" ");
      Serial.print(AudioMemoryUsageMax());
      Serial.println();
      Serial.println();
      AudioProcessorUsageMaxReset();  //We need to reset these values so we get a real idea of what the audio code is doing rather than just peaking in every half a second
      AudioMemoryUsageMaxReset();
    }
  }



  if (current_time - prev_time[6] > 100 * 1000 && 0) {
    prev_time[6] = current_time;

    // if (kick_peak.available()) {
    //   Serial.print(kick_peak.read() * 100.0);
    // }
    // Serial.print(" ");
    // if (snare_peak.available()) {
    //   Serial.print(snare_peak.read() * 100.0);
    // }
    // Serial.print(" ");
    // if (hat1_peak.available()) {
    //   Serial.print(hat1_peak.read() * 100.0);
    // }
    // Serial.print(" ");
    // if (hat2_peak.available()) {
    //   Serial.print(hat2_peak.read() * 100.0);
    // }
    // Serial.print(" ");
    // if (tom1_peak.available()) {
    //   Serial.print(tom1_peak.read() * 100.0);
    // }
    // Serial.print(" ");
    // if (tom2_peak.available()) {
    //   Serial.print(tom2_peak.read() * 100.0);
    // }
    // Serial.print(" ");
    // if (zap_peak.available()) {
    //   Serial.print(zap_peak.read() * 100.0);
    // }
    // Serial.print(" ");
    // if (bass_peak.available()) {
    //   Serial.print(bass_peak.read() * 100.0);
    // }
    Serial.print(" ");
    if (f_peak.available()) {
      Serial.print(f_peak.read() * 100.0);
    }
    Serial.print(" ");
    Serial.print(0);
    Serial.print(" ");
    Serial.println(100);
  }
}