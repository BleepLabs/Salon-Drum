#include "core_pins.h"
#include "usb_serial.h"


unsigned long current_time;
unsigned long prev_time[20];

uint16_t lut[2] = {};

float shape1[4098] = {};


#define s0 VERY_LOW_SPEED
#define s1 LOW_SPEED
#define s2 MED_SPEED
#define s3 HIGH_SPEED
#define s4 VERY_HIGH_SPEED


float POTexpo(byte j) {
  float t1 = (powf(pots[potorder[j - 1]] / 1023.0, 2.5) * 1023.0) / 1023.0;
  return t1;
}

float POTf(byte j) {
  float t1 = pots[potorder[j - 1]] / 1023.0;
  return t1;
}

float POT(byte j) {
  float t1 = pots[potorder[j - 1]];
  if (potorder[j - 1] == 49) {
    t1 = -1;
  }
  return t1;
}



void donk(byte sel, byte trigo) {
  if (trigo) {
    for (byte j = 0; j < 4; j++) {
      if (trig_out_sel[j] == sel) {
        trig_out_bank[j] = millis();
      }
    }
  }

  if (sel == 0) {
    kick_FM_env.trigger();
    kick_AM_env.trigger();
    kick_noise_AM_env.trigger();
    key_led[0] = millis();
  }
  if (sel == 1) {
    snare_FM_env.trigger();
    snare_wave_AM_env.trigger();
    snare_noise_AM_env.trigger();
    key_led[1] = millis();
  }

  if (sel == 2) {
    hat_wave_AM_env1.trigger();
    hat_noise_AM_env1.trigger();
    key_led[2] = millis();
  }

  if (sel == 3) {
    hat_wave_AM_env2.trigger();
    hat_noise_AM_env2.trigger();
    key_led[3] = millis();
  }


  if (sel == 4) {
    tom_FM_env1.trigger();
    tom_AM_env1.trigger();
    key_led[4] = millis();
  }


  if (sel == 5) {
    tom_FM_env2.trigger();
    tom_AM_env2.trigger();
    key_led[5] = millis();
  }

  if (sel == 6) {
    zap_FM_env1.trigger();
    zap_AM_env1.trigger();
    key_led[6] = millis();
  }
}

void readButtons() {
  //byte du1 = 1;
  digitalWrite(inLatchpin, 0);
  //delayMicroseconds(du1);
  digitalWrite(inLatchpin, 1);
  //delayMicroseconds(du1);
  uint16_t rawsr = 0;
  for (int i = 0; i < buttnum; i++) {
    prevRawButts[i] = rawButts[i];
    rawButts[i] = digitalRead(inDataPin);
    // delayMicroseconds(1);
    fell[i] = 0;
    rose[i] = 0;
    if (prevRawButts[i] == 1 && rawButts[i] == 0) {
      if (bounceTime[i] == 0) {
        bounceTime[i] = millis();
        debButts[i] = 0;
        fell[i] = 1;
        // Serial.print(" fell");
        // Serial.println(i);
      }
    }

    if (prevRawButts[i] == 0 && rawButts[i] == 1) {
      if (bounceTime[i] == 0) {
        rose[i] = 1;
        // Serial.print(" rose");
        // Serial.println(i);
      }
    }

    if (prevRawButts[i] == 0 && rawButts[i] == 1) {
      if (bounceTime[i] == 0) {
        bounceTime[i] = millis();
        debButts[i] = 1;
      }
    }

    if (millis() - bounceTime[i] > debTime && bounceTime[i] > 0) {
      bounceTime[i] = 0;
      debButts[i] = rawButts[i];
    }

    digitalWrite(inClockPin, 1);
    //delayMicroseconds(du1);
    digitalWrite(inClockPin, 0);
  }
}


float max_brightness = 1.0;
void set_hsv(byte pix, float fh, float fs, float fv) {
  byte RGB_calcs[3];
  byte RedLight;
  byte GreenLight;
  byte BlueLight;

  if (fs > 1.0) {
    fs = 1.0;
  }

  if (fv > 1.0) {
    fv = 1.0;
  }

  //wrap the hue around but if it's over 100 or under -100 cap it at that
  if (fh > 100) {
    fh = 100;
  }

  if (fh < -100) {
    fh = -100;
  }
  //keep subtracting or adding 1 until it's in the range of 0-1.0
  while (fh > 1.0) {
    fh -= 1.0;
  }
  while (fh < 0) {
    fh += 1.0;
  }

  byte h = fh * 255;
  byte s = fs * 255;
  byte v = fv * max_brightness * 255;

  h = (h * 192) / 256;            // 0..191
  unsigned int i = h / 32;        // We want a value of 0 thru 5
  unsigned int f = (h % 32) * 8;  // 'fractional' part of 'i' 0..248 in jumps

  unsigned int sInv = 255 - s;
  unsigned int fInv = 255 - f;
  byte pv = v * sInv / 256;  // pv will be in range 0 - 255
  byte qv = v * (256 - s * f / 256) / 256;
  byte tv = v * (256 - s * fInv / 256) / 256;

  switch (i) {
    case 0:
      RedLight = v;
      GreenLight = tv;
      BlueLight = pv;
      break;
    case 1:
      RedLight = qv;
      GreenLight = v;
      BlueLight = pv;
      break;
    case 2:
      RedLight = pv;
      GreenLight = v;
      BlueLight = tv;
      break;
    case 3:
      RedLight = pv;
      GreenLight = qv;
      BlueLight = v;
      break;
    case 4:
      RedLight = tv;
      GreenLight = pv;
      BlueLight = v;
      break;
    case 5:
      RedLight = v;
      GreenLight = pv;
      BlueLight = qv;
      break;
  }
  RGB_calcs[0] = RedLight;
  RGB_calcs[1] = GreenLight;
  RGB_calcs[2] = BlueLight;
  leds.setPixelColor(pix, RGB_calcs[0], RGB_calcs[1], RGB_calcs[2]);
}

int32_t fscale(float inputValue, float max, float curve) {
  curve = curve * -1.0;                       //log positive, expo negateive idk thats jsut how it is
  curve = powf(10, curve);                    // convert linear scale into logarithmic exponent for other pow function
  float normalizedCurVal = inputValue / max;  // normalize to 0 - 1 float. well jsuta little under 1.0
  int32_t rangedValue = (powf(normalizedCurVal, curve) * max);
  return (rangedValue);
}

#include <utility/imxrt_hw.h>


void setI2SFreq(int freq) {  //Teensy 4
  // PLL between 27*24 = 648MHz und 54*24=1296MHz
  int n1 = 4;  //SAI prescaler 4 => (n1*n2) = multiple of 4
  int n2 = 1 + (24000000 * 27) / (freq * 256 * n1);
  double C = ((double)freq * 256 * n1 * n2) / 24000000;
  int c0 = C;
  int c2 = 10000;
  int c1 = C * c2 - (c0 * c2);
  set_audioClock(c0, c1, c2, true);
  CCM_CS1CDR = (CCM_CS1CDR & ~(CCM_CS1CDR_SAI1_CLK_PRED_MASK | CCM_CS1CDR_SAI1_CLK_PODF_MASK))
               | CCM_CS1CDR_SAI1_CLK_PRED(n1 - 1)   // &0x07
               | CCM_CS1CDR_SAI1_CLK_PODF(n2 - 1);  // &0x3f
}


void printBits(byte myByte) {
  for (byte mask = 0x80; mask; mask >>= 1) {
    if (mask & myByte)
      Serial.print('1');
    else
      Serial.print('0');
  }
  Serial.println();
}


////////////smooth function
//based on https://playground.arduino.cc/Main/DigitalSmooth/

#define filterSamples 21                            // filterSamples should  be an odd number, no smaller than 3. Increase for more smoooothness
#define array_num 50                                //number of different smooths we can take, one for each pot
int sensSmoothArray[array_num][filterSamples + 1];  // array for holding raw sensor values for sensor1
byte couters[array_num];

float smooth(int array_sel, int input) {
  int j, k, temp, top, bottom;
  long total;
  int i;
  static int sorted[filterSamples];
  boolean done;

  i = (couters[array_sel] + 1) % filterSamples;  // increment counter and roll over if necc. -  % (modulo operator) rolls over variable
  sensSmoothArray[array_sel][i] = input;         // input new data into the oldest slot
  couters[array_sel] = i;
  // Serial.print(" ");
  // Serial.println(i);

  for (j = 0; j < filterSamples; j++) {  // transfer data array into anther array for sorting and averaging
    sorted[j] = sensSmoothArray[array_sel][j];
  }

  done = 0;            // flag to know when we're done sorting
  while (done != 1) {  // simple swap sort, sorts numbers from lowest to highest
    done = 1;
    for (j = 0; j < (filterSamples - 1); j++) {
      if (sorted[j] > sorted[j + 1]) {  // numbers are out of order - swap
        temp = sorted[j + 1];
        sorted[j + 1] = sorted[j];
        sorted[j] = temp;
        done = 0;
      }
    }
  }

  bottom = filterSamples - (filterSamples * .8);
  top = filterSamples - bottom;
  float dk = 0;
  total = 0;
  for (j = bottom; j < top; j++) {
    total += sorted[j];
    dk++;
  }

  return int(total / dk);
}