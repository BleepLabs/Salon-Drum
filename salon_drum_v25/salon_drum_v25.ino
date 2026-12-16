/*
The Salon Drum aka The Bleep Drum Set
Analog style drum machine

Designed for the 2024 Synth Salon
synth-salon.com


*/

//setting for the slight differnces in the prototypes
byte rotty = 2;
int led_step_offset = 11;
int off2 = 0;
byte set_menu = 0;
int displaying = 0;
int pot_diff_amt = 350;
int diff_count_max = 250;

uint32_t displaying_timer;

#define ENCODER_DO_NOT_USE_INTERRUPTS
#include <Encoder.h>
Encoder knobA(25, 26);
Encoder knobB(29, 30);

IntervalTimer myTimer;
float rise_time, decay_time;
#include <MIDI.h>
MIDI_CREATE_INSTANCE(HardwareSerial, Serial1, MIDI);

volatile byte um_type, um_note, um_velocity, um_channel, um_d1, um_d2, umidi_rec, rec_mode, click_note;
volatile byte midi_clk_mode = 0;
volatile byte playing = 0;
volatile int rtc;
volatile int main_clock_step, prev_main_clock_step;
volatile int fine_clock, prev_fine_clock;
volatile float midi_mult;
volatile float mmff;
volatile float midi_mults_bank[9] = { .0625, .125, .25, .5, 1, 2, 4, 8, 16 };
volatile byte cc_in_raw[8][128];
volatile float ccf[8][100];
volatile float var[8][100];
volatile byte midiccd[8];
volatile byte ccright[8];
volatile int seq_len = 16;
volatile int quant_fine;

#include <ADC.h>
#include <ADC_util.h>
ADC *adc = new ADC();  // adc object;

#include <WS2812Serial.h>
#define NUM_LEDS 90
#define DATA_PIN 35

byte drawingMemory[NUM_LEDS * 3];          //  3 bytes per LED
DMAMEM byte displayMemory[NUM_LEDS * 12];  // 12 bytes per LED
WS2812Serial leds(NUM_LEDS, displayMemory, drawingMemory, DATA_PIN, WS2812_GRB);
byte led_order[34] = { 1, 4, 7, 10, 14, 17, 20, 23, 35, 38, 41, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64, 66, 68, 70, 72, 74, 77, 79, 81, 83, 85, 87 };  //33
//byte led_order[34] = { 1, 4, 7, 10, 14, 17, 20, 23, 35, 38, 41, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64, 66, 68, 70, 72, 74, 76, 79, 81, 83, 85, 87,89  };  //33
//byte led_order[34] = { 1, 4, 7, 10, 14, 17, 20, 23, 35, 38, 41, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62, 64, 66, 68, 70, 72, 74, 77, 79, 81, 83, 85, 87 };  //33

uint32_t key_led[11];

#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <U8g2_for_Adafruit_GFX.h>

#define OLED_DC 9
#define OLED_CS 10
#define OLED_RST 6
Adafruit_SH1106G display = Adafruit_SH1106G(128, 64, &SPI, OLED_DC, OLED_RST, OLED_CS, 8000000UL);
U8G2_FOR_ADAFRUIT_GFX u8g2font;

#include "audio_cons.h"

#define DELAY_SIZE 22050
int16_t tape_delay_bank[DELAY_SIZE];
#define out_Latch_pin 3
#define outClockPin 4
#define outDataPin 5

#define analogPin 24

#define inLatchpin 39
#define inClockPin 38
#define inDataPin 37

#define synco 14
#define synci 33

#define to1 22
#define to2 17
#define to3 16
#define to4 15

#define ti1 28
#define ti2 36
#define ti3 41
#define ti4 34

#define encb_a 26
#define encb_b 25
#define encb_s 27

#define enca_a 30
#define enca_b 29
#define enca_s 31

byte sounds_to_trig[4] = { 0, 1, 2, 4 };

float fpot[50], rawfpot[50];
byte bass_gate_out;
byte mainmux, submux;
float pots[50];
float what;
int a1, smout;
byte potmux, muxmux;
byte msw;
uint32_t ua, ub;
int raw1, sm1;
byte adout;
float dist;
float pdpd;
byte ddivs[32] = { 3, 4, 6, 8, 16, 24, 32, 48, 64 };
byte ddsel;
uint32_t bigp, delto;
#define buttnum 40  //less buttons thatn that but 5x reg of 8
byte rawButts[buttnum];
byte prevRawButts[buttnum];
byte debButts[buttnum];
uint32_t bounceTime[buttnum];
int debTime = 20;
byte out_test1;
int testin1;
byte tick;
uint32_t htime, p_htime;
uint32_t hread, p_hread;
byte hall_mode;
uint32_t cuu, duu;
byte screen_tick;
//4,6 pot muxes, , 3 halls,0-1 cv
byte muxmuxorder[16] = { 4, 6, 8, 9, 10, 11, 14, 15, 12, 13, 0, 1, 3 };

byte potorder[60] = { 32, 33, 8, 9, 15, 14, 24, 25, 31, 30,
                      34, 35, 11, 10, 12, 13, 27, 26, 28, 29,
                      38, 39, 7, 6, 0, 1, 19, 18, 22, 49,
                      36, 37, 4, 5, 3, 2, 16, 17, 21, 49,
                      40, 41, 42, 43, 44, 45, 46, 47 };

byte potorder_rev[42] = { 24, 25, 35, 34, 32, 33, 23, 22, 2, 3, 13, 12, 14, 15, 5, 4, 36, 37, 27, 26, 0, 38, 28, 0, 6, 7, 17, 16, 18, 19, 9, 8, 0, 1, 10, 11, 30, 31, 20, 21, 40 };

byte buttorder[60] = { 33, 32, 39, 38, 37, 26, 25, 31, 30, 29, 18, 17, 23, 22, 21, 20, 10, 9, 8, 2, 6, 5 };
byte keyorder[60] = { 35, 34, 36, 27, 24, 28, 19, 16, 11, 3, 4 };

byte pm_bank[60] = {
  0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
  0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0
};

byte mm_bank[60] = {
  4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
  6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
  8, 9, 10, 11, 14, 15, 12, 13, 0, 1,
  3, 3, 3, 3, 3, 3, 3, 3
};

byte pot_display[41] = {
  1, 1, 2, 3, 4, 5, 6, 7, 10, 11,
  1, 1, 2, 3, 4, 5, 6, 7, 10, 12,
  1, 1, 2, 3, 4, 5, 6, 8, 10, 13,
  1, 1, 2, 3, 4, 5, 6, 8, 10, 14
};

int read_count;
int diff_count;
byte muxmode = 0;
int pot_loc;
uint32_t cu[5], du[5];


const float chromatic[100] = { 27.50000365, 29.13523896, 30.86771042, 32.7032, 34.64783346, 36.70810085, 38.89087812, 41.20345007, 43.65353471, 46.24930897, 48.99943599, 51.91309407, 55.00000728, 58.27047791, 61.73542083, 65.40639999, 69.29566692, 73.4162017, 77.78175623, 82.40690014, 87.30706942, 92.49861792, 97.99887197, 103.8261881, 110.0000146, 116.5409558, 123.4708417, 130.8128, 138.5913338, 146.8324034, 155.5635124, 164.8138003, 174.6141388, 184.9972358, 195.9977439, 207.6523763, 220.0000291, 233.0819116, 246.9416833, 261.6255999, 277.1826676, 293.6648067, 311.1270248, 329.6276005, 349.2282776, 369.9944716, 391.9954878, 415.3047525, 440.0000581, 466.1638231, 493.8833665, 523.2511997, 554.3653352, 587.3296134, 622.2540496, 659.2552009, 698.4565551, 739.9889431, 783.9909755, 830.6095048, 880.0001162, 932.3276461, 987.7667329, 1046.502399, 1108.73067, 1174.659227, 1244.508099, 1318.510402, 1396.91311, 1479.977886, 1567.981951, 1661.219009, 1760.000232, 1864.655292, 1975.533466, 2093.004798, 2217.46134, 2349.318453, 2489.016198, 2637.020803, 2793.82622, 2959.955772, 3135.963901, 3322.438019, 3520.000464, 3729.310584, 3951.066931, 4186.009596, 4434.92268, 4698.636906, 4978.032395, 5274.041605, 5587.652439, 5919.911543, 6271.927802, 6644.876037, 7040.000927, 7458.621167, 7902.133861, 8372.019192 };

char *note_names[] = {
  "A0", "Bb0", "B0", "C1", "Db1", "D1", "Eb1", "E1", "F1", "Gb1", "G1", "Ab1", "A1", "Bb1", "B1", "C2", "Db2", "D2", "Eb2", "E2", "F2", "Gb2", "G2", "Ab2", "A2", "Bb2", "B2", "C3", "Db3", "D3", "Eb3", "E3", "F3", "Gb3", "G3", "Ab3", "A3"
};

char *pot_var_names[] = { "Volume", "Distortion", "Volume", "Volume", "Volume", "Volume", "Volume", "Volume", "Wet / Dry", "Headphone\nVolume",
                          "Env Shape", "Start Pitch", "Pitch", "Pitch", "Pitch", "Starting Pitch", "Starting Pitch", "Adjust", "Rate", "Click\nVolume",
                          "Amp env attack", "pitch mod amount", "Band Pass\nFilter", "High Pass\nFilter", "High Pass\nFilter", "Amount of pitch\nmodulation", "Amount of pitch\nmodulation", "Volume", "Feedback high\npass filter", " ",
                          "Amp env decay", "Pitch env decay", "Amplitude envelope\nDecay", "Amplitude envelope\nDecay", "Amplitude envelope\nDecay",
                          "Amplitude envelope\nDecay", "Pitch envelope\nDecay", "Low Pass\nFilter", "Feedback", " " };

char *pot_var_unit[] = { "%", "%", " ", " ", " ", " ", " ", " ", " ", " ",
                         "", "Hz", " ", " ", " ", " ", " ", " ", " ", " ",
                         "millisec", "%", " ", " ", " ", " ", " ", " ", " ", " ",
                         "millisec", "millisec", " ", " ", " ", " ", " ", " ", " ", " ",
                         " ", " ", " ", " ", " ", " ", " ", " ", " ", " ",
                         " ", " ", " ", " ", " ", " ", " ", " ", " ", " " };

uint32_t dly_len;
byte testo[5];
byte fell[40], rose[40];
float cv1, cv2;
String seq_sel_string;
int dds_rate, dds_hz;
byte midi_clk_div;
int key_led_time = 225;
byte midi_rec;
int prev_tc1, tc1;
byte crashes = 0;
int slen = 4097;
int knobApos, knobBpos, prev_knobApos, prev_knobBpos;
int seq_rate;
byte seqs[16][10][64 * 12];             //sel,sound,step
byte freqs[16][64 * 12];                //sel,step
EXTMEM float knobseq[16][40][64 * 12];  //sel,knob,step
float pot_var[43];
float rec_var[43];


byte seq_sel = 0;
byte bass_toggle;


byte sound_sel = 0;
uint32_t accumulator[8] = {};
uint32_t increment[8] = {};
uint32_t waveindex[8] = {};
byte intertog;
int prev_bpm, bpm_enc, prev_bpm_enc;
byte tap_disp;
byte tap_tick;
int enc_freq;
byte first_bass = 1;
int bpm = 120;
int compare_sample[50];
uint32_t diff_acc[50];
byte this_pot_changed;
int sub_step_sel = -1;
float bass_freq = 220;  //actaul freq as vcf is set to it
uint32_t buttime[10];
byte seq_sel_mode;
byte erase_mode;
int sub_step_mode;
byte sub_step_flag[10][64];

int quant_clock;
uint32_t tap_bank[8];
int tap_time, tap_bpm, tap_calc;
int tap_count, prev_tap_count;
byte trig_in[4], prev_trig_in[4];
byte trig_in_pins[4] = { ti1, ti2, ti3, ti4 };
byte trig_out_pins[4] = { to1, to2, to3, to4 };
byte trig_in_sel[4] = { 0, 1, 2, 3 };
byte trig_out_sel[4] = { 0, 1, 2, 4 };
uint32_t trig_out_bank[4];
uint32_t synco_time;

int prev_seq_len;
int page_sel;
int page_amt = 1;
byte fx_mode = 0;
float fexp;
int seq_len_adj;
int for_start_a;
int for_end_a;
byte info;
byte bpm_chg;

#include "salon_drum_1.h"
#include "led_disp.h"
#include "printer.h"
#include "sound_settings.h"
#include "clk.h"
#include "set_loop.h"
