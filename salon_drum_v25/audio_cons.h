#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>

// GUItool: begin automatically generated code
AudioSynthWaveform       hat_waveform1;  //xy=211.3333282470703,323
AudioSynthWaveform       hat_waveform2;  //xy=227.3333282470703,369
AudioSynthWaveform       hat_waveform5;  //xy=237.3333282470703,531
AudioSynthWaveform       hat_waveform3;  //xy=248.3333282470703,413
AudioSynthWaveform       hat_waveform6;  //xy=254.3333282470703,576
AudioSynthWaveform       hat_waveform4;  //xy=268.3333282470703,460
AudioSynthWaveform       hat_waveform7;  //xy=275.3333282470703,621
AudioSynthWaveformDc     snare_dc;       //xy=277.33333587646484,1135.0000324249268
AudioSynthWaveform       hat_waveform8;  //xy=283.3333282470703,665
AudioSynthNoisePink      pink1;          //xy=349.3333549499512,911.0000286102295
AudioMixer4              hat_wave_submix_1; //xy=449.3333282470703,371
AudioEffectEnvelopeAdjustable snare_FM_env;   //xy=452.3332977294922,1188.000036239624
AudioMixer4              hat_wave_submix_2; //xy=457.3333282470703,583
AudioSynthWaveformDc     zap_dc;         //xy=458.3333282470703,1613
AudioSynthWaveformDc     tom_dc;         //xy=472.3333282470703,1316
AudioSynthWaveformDc     kick_dc;        //xy=508.3333282470703,150
AudioFilterStateVariable snare_noise_LP_1; //xy=582.3333587646484,1059.0000324249268
AudioMixer4              hat_wave_mix_1; //xy=638.3333282470703,485
AudioSynthWaveformModulated snare_wave_1;   //xy=667.333366394043,1183.0000352859497
AudioEffectEnvelopeAdjustable zap_FM_env1;    //xy=669.3333282470703,1643
AudioEffectEnvelopeAdjustable kick_FM_env;    //xy=682.3333282470703,153
AudioEffectEnvelopeAdjustable tom_FM_env2;    //xy=677.3333282470703,1431
AudioEffectEnvelopeAdjustable tom_FM_env1;    //xy=708.3333282470703,1294
AudioFilterStateVariable kick_noise_HP;        //xy=713.0000190734863,357.33333587646484
AudioFilterStateVariable hat_noise_LP1;  //xy=720.3333282470703,846
AudioFilterStateVariable hat_noise_LP2;  //xy=763.3333282470703,940
AudioFilterStateVariable hat_wave_LP2;   //xy=799.3333282470703,617
AudioFilterStateVariable snare_noise_HP_1; //xy=807.3333587646484,1050.0000324249268
AudioFilterStateVariable hat_wave_LP1;   //xy=831.3333282470703,473
AudioSynthWaveformDc     bass_dc;        //xy=836.3333282470703,1994
AudioSynthWaveformModulated bass_wave2;     //xy=859.3333282470703,1919
AudioSynthWaveformModulated bass_wave1;     //xy=861.3333282470703,1871
AudioMixer4              zap_FM_mix;     //xy=876.3333282470703,1657
AudioSynthWaveformModulated kick_wave_1;    //xy=884.3333282470703,154
AudioSynthWaveformModulated zap_wave1;      //xy=880.3333282470703,1765
AudioFilterStateVariable kick_noise_LP;        //xy=888.0000228881836,350.3333511352539
AudioSynthWaveformModulated tom_wave_2;     //xy=889.3333282470703,1424
AudioFilterStateVariable hat_noise_HP1;  //xy=949.3333282470703,843
AudioSynthWaveformModulated tom_wave_1;     //xy=953.3333282470703,1289
AudioEffectEnvelopeAdjustable snare_wave_AM_env; //xy=986.3333282470703,1164
AudioFilterStateVariable hat_wave_HP2;   //xy=993.3333282470703,625
AudioFilterStateVariable hat_noise_HP2;  //xy=992.3333282470703,937
AudioFilterStateVariable hat_wave_HP1;   //xy=1025.3333282470703,481
AudioEffectEnvelopeAdjustable bass_CUT_env1;  //xy=1061.3333282470703,1995
AudioEffectEnvelopeAdjustable kick_AM_env;    //xy=1073.3333282470703,149
AudioEffectEnvelopeAdjustable snare_noise_AM_env; //xy=1089.3333587646484,1025.0000324249268
AudioSynthWaveformModulated zap_wave2;      //xy=1096.3333282470703,1758
AudioEffectEnvelopeAdjustable tom_AM_env2;    //xy=1100.3333282470703,1472
AudioEffectEnvelopeAdjustable kick_noise_AM_env;   //xy=1118.0002136230469,372.3333387374878
AudioMixer4              bass_wave_mix;  //xy=1121.3333282470703,1893
AudioEffectEnvelopeAdjustable tom_AM_env1;    //xy=1171.3333282470703,1294
AudioMixer4              kick_mix_1;     //xy=1194.3333282470703,244
AudioEffectEnvelopeAdjustable hat_wave_AM_env2; //xy=1198.3333282470703,627
AudioEffectEnvelopeAdjustable hat_noise_AM_env1; //xy=1204.3333282470703,831
AudioEffectEnvelopeAdjustable hat_wave_AM_env1; //xy=1230.3333282470703,483
AudioEffectEnvelopeAdjustable hat_noise_AM_env2; //xy=1247.3333282470703,925
AudioFilterLadder        snare_wave_LP;  //xy=1270.3333282470703,1202
AudioEffectEnvelopeAdjustable zap_AM_env1;    //xy=1312.3333282470703,1665
AudioFilterLadder        bass_ladder;    //xy=1317.3333282470703,1943
AudioFilterStateVariable snare_wave_HP;  //xy=1367.3333282470703,1091
AudioEffectWaveshaper    kick_shaper_1;  //xy=1392.3333282470703,234
AudioMixer4              snare_mixer_1;  //xy=1448.3333282470703,978
AudioMixer4              zap_mixer1;     //xy=1446.3333282470703,1501
AudioMixer4              hat_mixer_1;    //xy=1490.3333282470703,632
AudioMixer4              hat_mixer_2;    //xy=1493.3333282470703,804
AudioEffectEnvelopeAdjustable bass_AM_env;    //xy=1507.3333282470703,1882
AudioMixer4              kick_mix_2;     //xy=1556.3333282470703,159
AudioMixer4              mixerB;         //xy=1681.3333282470703,1006
AudioAnalyzePeak         tom1_peak;      //xy=1694.3333282470703,1264
AudioAnalyzePeak         tom2_peak;      //xy=1713.3333282470703,1367
AudioMixer4              mixerA;         //xy=1725.3333282470703,888
AudioAnalyzePeak         zap_peak;       //xy=1729.3333282470703,1485
AudioAnalyzePeak         bass_peak;      //xy=1753.3333282470703,1691
AudioAnalyzePeak         kick_peak;      //xy=1799.3333282470703,153
AudioAnalyzePeak         snare_peak;     //xy=1808.3333282470703,1157
AudioAnalyzePeak         hat1_peak;      //xy=1824.3333282470703,598
AudioMixer4              mixerF;         //xy=1836.3333282470703,976
AudioAnalyzePeak         hat2_peak;      //xy=1839.3333282470703,747
AudioSynthWaveformModulated click_wave;     //xy=1894.3333282470703,1508
AudioAnalyzePeak         f_peak;         //xy=1975.3333282470703,1379
AudioFilterStateVariable fx_filter;      //xy=1999.3333282470703,998
AudioEffectEnvelopeAdjustable click_AM_env;   //xy=2093.3333282470703,1494
AudioEffectTapeDelay     delay1;         //xy=2156.3333282470703,1218
AudioMixer4              delay_mixer;    //xy=2190.3333282470703,1069
AudioMixer4              mixer_out_L;    //xy=2225.3333282470703,893
AudioAmplifier           amp1;           //xy=2356.3333282470703,896
AudioOutputI2S           i2s1;           //xy=2513.3333282470703,890

AudioConnection          patchCord1(hat_waveform1, 0, hat_wave_submix_1, 0);
AudioConnection          patchCord2(hat_waveform2, 0, hat_wave_submix_1, 1);
AudioConnection          patchCord3(hat_waveform5, 0, hat_wave_submix_2, 0);
AudioConnection          patchCord4(hat_waveform3, 0, hat_wave_submix_1, 2);
AudioConnection          patchCord5(hat_waveform6, 0, hat_wave_submix_2, 1);
AudioConnection          patchCord6(hat_waveform4, 0, hat_wave_submix_1, 3);
AudioConnection          patchCord7(hat_waveform7, 0, hat_wave_submix_2, 2);
AudioConnection          patchCord8(snare_dc, snare_FM_env);
AudioConnection          patchCord9(hat_waveform8, 0, hat_wave_submix_2, 3);
AudioConnection          patchCord10(pink1, 0, snare_noise_LP_1, 0);
AudioConnection          patchCord11(pink1, 0, hat_noise_LP1, 0);
AudioConnection          patchCord12(pink1, 0, hat_noise_LP2, 0);
AudioConnection          patchCord13(pink1, 0, kick_noise_HP, 0);
AudioConnection          patchCord14(hat_wave_submix_1, 0, hat_wave_mix_1, 0);
AudioConnection          patchCord15(snare_FM_env, 0, snare_wave_1, 0);
AudioConnection          patchCord16(hat_wave_submix_2, 0, hat_wave_mix_1, 1);
AudioConnection          patchCord17(zap_dc, zap_FM_env1);
AudioConnection          patchCord18(tom_dc, tom_FM_env1);
AudioConnection          patchCord19(tom_dc, tom_FM_env2);
AudioConnection          patchCord20(kick_dc, kick_FM_env);
AudioConnection          patchCord21(snare_noise_LP_1, 0, snare_noise_HP_1, 0);
AudioConnection          patchCord22(hat_wave_mix_1, 0, hat_wave_LP1, 0);
AudioConnection          patchCord23(hat_wave_mix_1, 0, hat_wave_LP2, 0);
AudioConnection          patchCord24(snare_wave_1, snare_wave_AM_env);
AudioConnection          patchCord25(zap_FM_env1, 0, zap_FM_mix, 0);
AudioConnection          patchCord26(kick_FM_env, 0, kick_wave_1, 0);
AudioConnection          patchCord27(tom_FM_env2, 0, tom_wave_2, 0);
AudioConnection          patchCord28(tom_FM_env1, 0, tom_wave_1, 0);
AudioConnection          patchCord29(kick_noise_HP, 2, kick_noise_LP, 0);
AudioConnection          patchCord30(hat_noise_LP1, 0, hat_noise_HP1, 0);
AudioConnection          patchCord31(hat_noise_LP2, 0, hat_noise_HP2, 0);
AudioConnection          patchCord32(hat_wave_LP2, 0, hat_wave_HP2, 0);
AudioConnection          patchCord33(snare_noise_HP_1, 2, snare_noise_AM_env, 0);
AudioConnection          patchCord34(hat_wave_LP1, 0, hat_wave_HP1, 0);
AudioConnection          patchCord35(bass_dc, bass_CUT_env1);
AudioConnection          patchCord36(bass_wave2, 0, bass_wave_mix, 1);
AudioConnection          patchCord37(bass_wave1, 0, bass_wave_mix, 0);
AudioConnection          patchCord38(zap_FM_mix, 0, zap_wave1, 0);
AudioConnection          patchCord39(kick_wave_1, kick_AM_env);
AudioConnection          patchCord40(zap_wave1, 0, zap_FM_mix, 1);
AudioConnection          patchCord41(zap_wave1, 0, zap_wave2, 0);
AudioConnection          patchCord42(kick_noise_LP, 0, kick_noise_AM_env, 0);
AudioConnection          patchCord43(tom_wave_2, tom_AM_env2);
AudioConnection          patchCord44(hat_noise_HP1, 2, hat_noise_AM_env1, 0);
AudioConnection          patchCord45(tom_wave_1, tom_AM_env1);
AudioConnection          patchCord46(snare_wave_AM_env, 0, snare_wave_LP, 0);
AudioConnection          patchCord47(hat_wave_HP2, 2, hat_wave_AM_env2, 0);
AudioConnection          patchCord48(hat_noise_HP2, 2, hat_noise_AM_env2, 0);
AudioConnection          patchCord49(hat_wave_HP1, 2, hat_wave_AM_env1, 0);
AudioConnection          patchCord50(bass_CUT_env1, 0, bass_ladder, 1);
AudioConnection          patchCord51(kick_AM_env, 0, kick_mix_1, 0);
AudioConnection          patchCord52(kick_AM_env, 0, kick_mix_2, 0);
AudioConnection          patchCord53(snare_noise_AM_env, 0, snare_mixer_1, 0);
AudioConnection          patchCord54(zap_wave2, 0, zap_FM_mix, 2);
AudioConnection          patchCord55(zap_wave2, zap_AM_env1);
AudioConnection          patchCord56(tom_AM_env2, 0, mixerB, 1);
AudioConnection          patchCord57(tom_AM_env2, 0, tom2_peak, 0);
AudioConnection          patchCord58(kick_noise_AM_env, 0, kick_mix_2, 2);
AudioConnection          patchCord59(kick_noise_AM_env, 0, kick_mix_1, 1);
AudioConnection          patchCord60(bass_wave_mix, 0, bass_ladder, 0);
AudioConnection          patchCord61(tom_AM_env1, 0, mixerB, 0);
AudioConnection          patchCord62(tom_AM_env1, 0, tom1_peak, 0);
AudioConnection          patchCord63(kick_mix_1, kick_shaper_1);
AudioConnection          patchCord64(hat_wave_AM_env2, 0, hat_mixer_2, 0);
AudioConnection          patchCord65(hat_noise_AM_env1, 0, hat_mixer_1, 1);
AudioConnection          patchCord66(hat_wave_AM_env1, 0, hat_mixer_1, 0);
AudioConnection          patchCord67(hat_noise_AM_env2, 0, hat_mixer_2, 1);
AudioConnection          patchCord68(snare_wave_LP, 0, snare_wave_HP, 0);
AudioConnection          patchCord69(zap_AM_env1, 0, zap_mixer1, 0);
AudioConnection          patchCord70(bass_ladder, bass_AM_env);
AudioConnection          patchCord71(snare_wave_HP, 2, snare_mixer_1, 1);
AudioConnection          patchCord72(kick_shaper_1, 0, kick_mix_2, 1);
AudioConnection          patchCord73(snare_mixer_1, 0, mixerA, 3);
AudioConnection          patchCord74(snare_mixer_1, snare_peak);
AudioConnection          patchCord75(zap_mixer1, 0, mixerB, 2);
AudioConnection          patchCord76(zap_mixer1, zap_peak);
AudioConnection          patchCord77(hat_mixer_1, 0, mixerA, 1);
AudioConnection          patchCord78(hat_mixer_1, hat1_peak);
AudioConnection          patchCord79(hat_mixer_2, 0, mixerA, 2);
AudioConnection          patchCord80(hat_mixer_2, hat2_peak);
AudioConnection          patchCord81(bass_AM_env, 0, mixerB, 3);
AudioConnection          patchCord82(bass_AM_env, 0, bass_peak, 0);
AudioConnection          patchCord83(kick_mix_2, 0, mixerA, 0);
AudioConnection          patchCord84(kick_mix_2, kick_peak);
AudioConnection          patchCord85(mixerB, 0, mixerF, 1);
AudioConnection          patchCord86(mixerA, 0, mixerF, 0);
AudioConnection          patchCord87(mixerF, f_peak);
AudioConnection          patchCord88(mixerF, 0, mixer_out_L, 2);
AudioConnection          patchCord89(mixerF, 0, fx_filter, 0);
AudioConnection          patchCord90(click_wave, click_AM_env);
AudioConnection          patchCord91(fx_filter, 2, delay_mixer, 0);
AudioConnection          patchCord92(click_AM_env, 0, mixer_out_L, 3);
AudioConnection          patchCord93(delay1, 0, delay_mixer, 1);
AudioConnection          patchCord94(delay_mixer, 0, mixer_out_L, 1);
AudioConnection          patchCord95(delay_mixer, delay1);
AudioConnection          patchCord96(mixer_out_L, amp1);
AudioConnection          patchCord97(amp1, 0, i2s1, 0);
AudioConnection          patchCord98(amp1, 0, i2s1, 1);

AudioControlSGTL5000     sgtl5000_1;     //xy=1371.3333282470703,2045
// GUItool: end automatically generated code
