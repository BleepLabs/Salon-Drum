
//to tune the sounds I made a processing sketch that sends lots of ccs 

void update_sounds() {

  float hp_lvl = POTf(10) * .9;
  amp1.gain(hp_lvl);
  // amp2.gain(hp_lvl);


  float wd = (POTf(9) * 1.2) - .1;
  if (wd < 0) {
    wd = 0;
  }
  if (wd > 1) {
    wd = 1;
  }
  mixer_out_L.gain(0, 0);
  mixer_out_L.gain(1, 1.0 - wd);
  mixer_out_L.gain(2, wd);  //dry

  // mixer_out_R.gain(0, 0);
  // mixer_out_R.gain(1, POTf(9));
  // mixer_out_R.gain(2, 1.0 - POTf(9));  //dry

  fexp = POTexpo(29) * 10000.0;
  fx_filter.frequency(fexp);

  delay_mixer.gain(0, .75);
  delay_mixer.gain(1, POTf(39));



  if (fx_mode == 0) {  //free
    dly_len = (1.0 - POTexpo(19)) * DELAY_SIZE - 1;
  }

  if (fx_mode == 1) {  //sync
    ddsel = POTf(19) * 9.0;
    what = (1.0 / (60.0 / bpm * ddivs[ddsel]));

    float ds = 22050.0;
    dly_len = what * ds;
  }
  delay1.length(dly_len);





  byte row = 25;
  float clicklvl = (POTf(20) * .7) - .1;
  if (clicklvl < 0) {
    clicklvl = 0;
  }
  mixer_out_L.gain(3, clicklvl);  //click


  byte ch = 6;

  dist = ((POTf(2)) * -1.2) + .2;
  if (dist > 0) {
    dist = 0;
  }
  pot_var[2] = dist;

  var[ch][0] = 2.0;                          //kick wave FM env attack
  var[ch][1] = 200.0 + (POTf(32) * 5000.0);  // 914.240;   //kick wave FM env decay
  pot_var[32] = var[ch][1];

  pot_var[21] = POTf(21) * 150.0;

  var[ch][3] = pot_var[21];  //15.200;    //kick wave AM env attach
  pot_var[31] = 200.0 + POTf(31) * 5000.0;
  var[ch][4] = pot_var[31];  //2000.000;  //kick wave AM env decay

  //pot_var[11] = (POTf(11) * -2.0);
  var[ch][5] = POTexpo(11) * -2.0;  //-1.022;    //kick wave AM enc shape
  var[ch][2] = var[ch][5];          //-1.6;      //kick wave FM env shape
  pot_var[11] = var[ch][5];

  pot_var[12] = 10 + (POTf(12) * 120.0);
  var[ch][6] = pot_var[12];  //55;        //kick wave freq
  pot_var[22] = 0 + POTf(22) * 8;
  var[ch][7] = pot_var[22];  //4.205;     //kick wave mod
  var[ch][8] = .95;          //kick mix1 to shaper
  var[ch][9] = 0;            //kick dry level
  pot_var[1] = POTf(1) * 1.2;
  var[ch][10] = pot_var[1];  //kick wet level


  kick_FM_env.attack(var[ch][0]);  //kick wave FM env attack
  kick_FM_env.decay(var[ch][1]);   //kick wave FM env decay
  kick_FM_env.shape(var[ch][2]);   //kick wave FM env shape


  kick_AM_env.attack(var[ch][3]);  //kick wave AM env attach

  kick_AM_env.decay(var[ch][4]);  //kick wave AM env decay
  kick_AM_env.shape(var[ch][5]);  //kick wave AM enc shape
  //kick_AM_env.attackShape(-.1); ///not working kills it???

  kick_wave_1.frequency(var[ch][6]);            //kick wave freq
  kick_wave_1.frequencyModulation(var[ch][7]);  //kick wave mod
  kick_mix_1.gain(0, 1);                        //kick mix1 to shaper

  kick_noise_AM_env.attack(0);     //kick wave AM env attach
  kick_noise_AM_env.decay(200.0);  //kick wave AM env decay
  kick_noise_AM_env.shape(-1.5);   //kick wave AM enc shape


  hat_wave_LP1.frequency(2093.0048);  //hat1 wave LP
  hat_wave_LP1.resonance(.8);         //hat1 wave LP res
  hat_wave_HP1.frequency(6271.9278);  //hat1 wave HP
  hat_wave_HP1.resonance(.95);        //hat1 wave HP res

  kick_mix_2.gain(0, 0);            //kick dry level
  kick_mix_2.gain(1, var[ch][10]);  //kick wet level
  kick_mix_2.gain(2, 0);            //noise

  kick_mix_1.gain(0, 1);  //wave
  kick_mix_1.gain(1, 0);  //noise into shaper

  kick_shaper_1.shape(dist);

  ch = 2;
  if (midiccd[ch] == 0) {

    float sh1 = -1.4;
    var[ch][0] = 1;                  //hat1 wave AM env attach
    var[ch][1] = POTf(34) * 3000.0;  //375.694;   //hat1 wave AM env decay
    var[ch][2] = sh1;                //hat1 wave AM enc shape
    var[ch][3] = 23000;              //hat1 wave LP
    var[ch][4] = .7;                 //hat1 wave LP res
    var[ch][5] = POTf(24) * 6000.0;  //3077.824;  //hat1 wave HP
    var[ch][6] = .7;                 //hat1 wave LP res
    var[ch][7] = 1.0 - POTf(14);     //hat1 wave lvl

    var[ch][8] = 1;                   //hat1 noise AM env attach
    var[ch][9] = POTf(34) * 1800.0;   //333;         //hat1 noise AM env decay
    var[ch][10] = sh1;                //hat1 noise AM enc shape
    var[ch][11] = 23000;              //hat1 noise LP
    var[ch][12] = .85;                //hat1 noise LP res
    var[ch][13] = POTf(24) * 2700.0;  //14141.610;  //hat1 noise HP
    var[ch][14] = 1.471;              //hat1 noise HP res
    var[ch][15] = POTf(14);           //hat1 noise lvl

    var[ch][row + 0] = 1;                  //hat1 wave AM env attach
    var[ch][row + 1] = POTf(35) * 3000.0;  //375.694;   //hat1 wave AM env decay
    var[ch][row + 2] = sh1;                //hat1 wave AM enc shape
    var[ch][row + 3] = 23000;              //hat1 wave LP
    var[ch][row + 4] = .7;                 //hat1 wave LP res
    var[ch][row + 5] = POTf(25) * 6000.0;  //3077.824;  //hat1 wave HP
    var[ch][row + 6] = .7;                 //hat1 wave LP res
    var[ch][row + 7] = 1.0 - POTf(15);     //hat1 wave lvl

    var[ch][row + 8] = 1;                   //hat1 noise AM env attach
    var[ch][row + 9] = POTf(35) * 2700.0;   //333;         //hat1 noise AM env decay
    var[ch][row + 10] = sh1;                //hat1 noise AM enc shape
    var[ch][row + 11] = 23000;              //hat1 noise LP
    var[ch][row + 12] = .85;                //hat1 noise LP res
    var[ch][row + 13] = POTf(25) * 2400.0;  //14141.610;  //hat1 noise HP
    var[ch][row + 14] = 1.471;              //hat1 noise HP res
    var[ch][row + 15] = POTf(15);           //hat1 noise lvl

    // var[ch][row + 0] = 0.0000;    //hat2 wave AM env attach
    // var[ch][row + 1] = 1080;      //hat2 wave AM env decay
    // var[ch][row + 2] = -1.179;    //hat2 wave AM enc shape
    // var[ch][row + 3] = 23000;     //hat2 wave LP
    // var[ch][row + 4] = .7;        //hat2 wave LP res
    // var[ch][row + 5] = 5322.163;  //hat2 wave HP
    // var[ch][row + 6] = .7;        //hat2 wave LP res
    // var[ch][row + 7] = .75;       //hat2 wave lvl

    // var[ch][row + 8] = 6;           //hat2 noise AM env attach
    // var[ch][row + 9] = 1817.127;    //hat2 noise AM env decay
    // var[ch][row + 10] = -1.093;     //hat2 noise AM enc shape
    // var[ch][row + 11] = 20000;      //hat2 noise LP
    // var[ch][row + 12] = .7;         //hat2 noise LP res
    // var[ch][row + 13] = 17222.121;  //hat2 noise HP
    // var[ch][row + 14] = 2.257;      //hat2 noise HP res
    // var[ch][row + 15] = .25;        //hat2 noise lvl
  }

  if (midiccd[ch] == 1) {
    var[ch][0] = ccf[ch][0] * 100.0;       //hat1 wave AM env attach
    var[ch][1] = ccf[ch][1] * 500.0;       //hat1 wave AM env decay
    var[ch][2] = (ccf[ch][2] * 2.5) - 2;   //hat1 wave AM enc shape
    var[ch][3] = ccf[ch][3] * 23000.0;     //hat1 wave LP
    var[ch][4] = (ccf[ch][4] * 5.0) + .7;  //hat1 wave LP res
    var[ch][5] = ccf[ch][5] * 22000.0;     //hat1 wave HP
    var[ch][6] = (ccf[ch][6] * 5.0) + .7;  //hat1 wave HP res
    var[ch][7] = ccf[ch][7];               //hat1 wave lvl

    var[ch][8] = ccf[ch][8] * 100.0;         //hat1 noise AM env attach
    var[ch][9] = ccf[ch][9] * 500.0;         //hat1 noise AM env decay
    var[ch][10] = (ccf[ch][10] * 2.5) - 2;   //hat1 noise AM enc shape
    var[ch][11] = ccf[ch][11] * 23000.0;     //hat1 noise LP
    var[ch][12] = (ccf[ch][12] * 5.0) + .7;  //hat1 noise LP res
    var[ch][13] = ccf[ch][13] * 22000.0;     //hat1 noise HP
    var[ch][14] = (ccf[ch][14] * 5.0) + .7;  //hat1 noise HP res
    var[ch][15] = ccf[ch][15];               //hat1 noise lvl

    var[ch][0] = ccf[ch][row + 0] * 100.0;       //hat2 wave AM env attach
    var[ch][1] = ccf[ch][row + 1] * 2000.0;      //hat2 wave AM env decay
    var[ch][2] = (ccf[ch][row + 2] * 2.5) - 2;   //hat2 wave AM enc shape
    var[ch][3] = ccf[ch][row + 3] * 23000.0;     //hat2 wave LP
    var[ch][4] = (ccf[ch][row + 4] * 5.0) + .7;  //hat2 wave LP res
    var[ch][5] = ccf[ch][row + 5] * 23000.0;     //hat2 wave HP
    var[ch][6] = (ccf[ch][row + 6] * 5.0) + .7;  //hat2 wave HP res
    var[ch][7] = ccf[ch][row + 7];               //hat2 wave lvl

    var[ch][row + 0] = ccf[ch][row + 8] * 100.0;        //hat2 noise AM env attach
    var[ch][row + 1] = ccf[ch][row + 9] * 2000.0;       //hat2 noise AM env decay
    var[ch][row + 2] = (ccf[ch][row + 10] * 2.5) - 2;   //hat2 noise AM enc shape
    var[ch][row + 3] = ccf[ch][row + 11] * 22000.0;     //hat2 noise LP
    var[ch][row + 4] = (ccf[ch][row + 12] * 5.0) + .7;  //hat2 noise LP res
    var[ch][row + 5] = ccf[ch][row + 13] * 22000.0;     //hat2 noise HP
    var[ch][row + 6] = (ccf[ch][row + 14] * 5.0) + .7;  //hat2 noise HP res
    var[ch][row + 7] = ccf[ch][row + 15];               //hat2 noise lvl
  }

  hat_wave_AM_env1.attack(var[ch][0]);  //hat1 wave AM env attach
  hat_wave_AM_env1.decay(var[ch][1]);   //hat1 wave AM env decay
  hat_wave_AM_env1.shape(var[ch][2]);   //hat1 wave AM enc shape
  hat_wave_LP1.frequency(var[ch][3]);   //hat1 wave LP
  hat_wave_LP1.resonance(var[ch][4]);   //hat1 wave LP res
  hat_wave_HP1.frequency(var[ch][5]);   //hat1 wave HP
  hat_wave_HP1.resonance(var[ch][6]);   //hat1 wave HP res
  hat_mixer_1.gain(0, var[ch][7]);      //hat1 wave lvl

  hat_noise_AM_env1.attack(var[ch][8]);  //hat1 noise AM env attach
  hat_noise_AM_env1.decay(var[ch][9]);   //hat1 noise AM env decay
  hat_noise_AM_env1.shape(var[ch][10]);  //hat1 noise AM enc shape
  hat_noise_LP1.frequency(var[ch][11]);  //hat1 noise LP
  hat_noise_LP1.resonance(var[ch][12]);  //hat1 noise LP res
  hat_noise_HP1.frequency(var[ch][13]);  //hat1 noise HP
  hat_noise_HP1.resonance(var[ch][14]);  //hat1 noise HP res
  hat_mixer_1.gain(1, var[ch][15]);      //hat1 noise lvl
  mixerA.gain(1, POTf(4) * 1);

  hat_wave_AM_env2.attack(var[ch][row + 0]);  //hat2 wave AM env attach
  hat_wave_AM_env2.decay(var[ch][row + 1]);   //hat2 wave AM env decay
  hat_wave_AM_env2.shape(var[ch][row + 2]);   //hat2 wave AM enc shape
  hat_wave_LP2.frequency(var[ch][row + 3]);   //hat2 wave LP
  hat_wave_LP2.resonance(var[ch][row + 4]);   //hat2 wave LP res
  hat_wave_HP2.frequency(var[ch][row + 5]);   //hat2 wave HP
  hat_wave_HP2.resonance(var[ch][row + 6]);   //hat2 wave HP res
  hat_mixer_2.gain(0, var[ch][row + 7]);      //hat2 wave lvl

  hat_noise_AM_env2.attack(var[ch][row + 8]);  //hat2 noise AM env attach
  hat_noise_AM_env2.decay(var[ch][row + 9]);   //hat2 noise AM env decay
  hat_noise_AM_env2.shape(var[ch][row + 10]);  //hat2 noise AM enc shape
  hat_noise_LP2.frequency(var[ch][row + 11]);  //hat2 noise LP
  hat_noise_LP2.resonance(var[ch][row + 12]);  //hat2 noise LP res
  hat_noise_HP2.frequency(var[ch][row + 13]);  //hat2 noise HP
  hat_noise_HP2.resonance(var[ch][row + 14]);  //hat2 noise HP res
  hat_mixer_2.gain(1, var[ch][row + 15]);      //hat2 noise lvl
  mixerA.gain(2, POTf(5) * 1);

  ch = 4;
  if (midiccd[ch] == 0) {
    var[ch][0] = 2;                 //snare wave FM env attack
    var[ch][1] = 140;               //144.265;  //snare wave FM env decay
    var[ch][2] = -1.557;            //snare wave FM env shape
    var[ch][3] = 3.0000;            //snare wave AM env attach
    var[ch][4] = POTf(33) * 800.0;  //395.685;  //snare wave AM env decay
    var[ch][5] = -1.207;            //snare wave AM enc shape
    var[ch][6] = 148;               //POTf(13) * 270.0;              //148;      //snare wave freq
    var[ch][7] = 4;                 //snare wave mod

    var[ch][8] = POTf(13) * 1000.0;  //124.886;  //snare wave LP cut
    var[ch][9] = 0.7000;             //snare wave LP res
    var[ch][10] = 10;                //snare wave HP cut
    var[ch][11] = 0.8400;            //snare wave HP res
    var[ch][12] = .8;                //snare wave level

    var[ch][row + 0] = 1.0000;                     //pink 1 amp
    var[ch][row + 1] = 22000;                      //snare noise LP cut
    var[ch][row + 2] = .7;                         //snare noise LP res
    var[ch][row + 3] = POTf(23) * 3000.0;          //snare noise HP cut
    var[ch][row + 4] = 0.8000;                     //snare noise HP res
    var[ch][row + 5] = 0.0000;                     //snare noise AM attack
    var[ch][row + 6] = 500 + (POTf(33) * 2000.0);  //338.277;   //snare noise AM decay
    var[ch][row + 7] = -1.5;                       //snare noise AM shape
    var[ch][row + 8] = .8;                         //snare noise level
  }

  if (midiccd[ch] == 1) {
    var[ch][0] = ccf[ch][0] * 50.0;          //snare wave FM env attack
    var[ch][1] = ccf[ch][1] * 500.0;         //snare wave FM env decay
    var[ch][2] = (ccf[ch][2] * 2.5) - 2.0;   //snare wave FM env shape
    var[ch][3] = ccf[ch][3] * 50.0;          //snare wave AM env attach
    var[ch][4] = ccf[ch][4] * 500.0;         //snare wave AM env decay
    var[ch][5] = (ccf[ch][5] * 2.5) - 2.0;   //snare wave AM enc shape
    var[ch][6] = ccf[ch][6] * 300.0;         //snare wave freq
    var[ch][7] = ccf[ch][7] * 8.0;           //snare wave mod
    var[ch][8] = ccf[ch][8] * 3000.0;        //snare wave LP cut
    var[ch][9] = (ccf[ch][9] * 2.0);         //snare wave LP res
    var[ch][10] = ccf[ch][10] * 600;         //snare wave HP cut
    var[ch][11] = (ccf[ch][11] * 2.0) + .7;  //snare wave HP res
    var[ch][12] = ccf[ch][12];               //snare wave level

    var[ch][row + 0] = ccf[ch][row + 0];                //pink 1 amp
    var[ch][row + 1] = ccf[ch][row + 1] * 22000.0;      //snare noise LP cut
    var[ch][row + 2] = (ccf[ch][row + 2] * 1.8);        //snare noise LP res
    var[ch][row + 3] = ccf[ch][row + 3] * 22000.0;      //snare noise HP cut
    var[ch][row + 4] = (ccf[ch][row + 4] * 2.0) + .7;   //snare noise HP res
    var[ch][row + 5] = ccf[ch][row + 5] * 50.0;         //snare noise AM attack
    var[ch][row + 6] = ccf[ch][row + 6] * 400.0;        //snare noise AM decay
    var[ch][row + 7] = (ccf[ch][row + 7] * 3.0) - 2.0;  //snare noise AM shape
    var[ch][row + 8] = ccf[ch][row + 8];                //snare noise level
  }

  snare_FM_env.attack(var[ch][0]);               //snare wave FM env attack
  snare_FM_env.decay(var[ch][1]);                //snare wave FM env decay
  snare_FM_env.shape(var[ch][2]);                //snare wave FM env shape
  snare_wave_AM_env.attack(var[ch][3]);          //snare wave AM env attach
  snare_wave_AM_env.decay(var[ch][4]);           //snare wave AM env decay
  snare_wave_AM_env.shape(var[ch][5]);           //snare wave AM enc shape
  snare_wave_1.frequency(var[ch][6]);            //snare wave freq
  snare_wave_1.frequencyModulation(var[ch][7]);  //snare wave mod

  snare_wave_LP.frequency(var[ch][8]);   //snare noise LP cut
  snare_wave_LP.resonance(var[ch][9]);   //snare noise LP res
  snare_wave_HP.frequency(var[ch][10]);  //snare noise HP cut
  snare_wave_HP.resonance(var[ch][11]);  //snare noise HP res
  snare_mixer_1.gain(1, var[ch][12]);    //snare wave level


  snare_noise_LP_1.frequency(var[ch][row + 1]);  //snare noise LP cut
  snare_noise_LP_1.resonance(var[ch][row + 2]);  //snare noise LP res
  snare_noise_HP_1.frequency(var[ch][row + 3]);  //snare noise HP cut
  snare_noise_HP_1.resonance(var[ch][row + 4]);  //snare noise HP res
  snare_noise_AM_env.attack(var[ch][row + 5]);   //snare noise AM attack
  snare_noise_AM_env.decay(var[ch][row + 6]);    //snare noise AM decay
  snare_noise_AM_env.shape(var[ch][row + 7]);    //snare noise AM shape
  snare_mixer_1.gain(0, var[ch][row + 8]);       //snare noise level
  mixerA.gain(3, POTf(3) * 2.0);
  snare_mixer_1.gain(2, .5);

  ch = 5;

  var[ch][0] = 8;                  //tom1 wave FM env attack
  var[ch][1] = POTf(36) * 1000.0;  //tom1 wave FM env decay
  var[ch][2] = -1.5971;            //tom1 wave FM env shape
  var[ch][3] = 8;                  //tom1 wave AM env attach
  var[ch][4] = POTf(36) * 2000.0;  //tom1 wave AM env decay
  var[ch][5] = -1.3582;            //tom1 wave AM enc shape
  var[ch][6] = POTf(16) * 1800.0;  //880        //tom1 wave freq
  var[ch][7] = POTf(26) * 8.0;     //2.4225;        //tom1 wave mod
  var[ch][8] = 0;                  //tom1 mix1 to shaper
  var[ch][9] = POTf(6) * .7;       //tom1 dry level
  var[ch][10] = 0;                 //tom1 wet level


  var[ch][row + 0] = 8;                  //tom1 wave FM env attack
  var[ch][row + 1] = POTf(37) * 1000.0;  //tom1 wave FM env decay
  var[ch][row + 2] = -1.5971;            //tom1 wave FM env shape
  var[ch][row + 3] = 8;                  //tom1 wave AM env attach
  var[ch][row + 4] = POTf(37) * 2000.0;  //tom1 wave AM env decay
  var[ch][row + 5] = -1.3582;            //tom1 wave AM enc shape
  var[ch][row + 6] = POTf(17) * 1800.0;  //880        //tom1 wave freq
  var[ch][row + 7] = POTf(27) * 8.0;     //2.4225;        //tom1 wave mod
  var[ch][row + 8] = 0;                  //tom1 mix1 to shaper
  var[ch][row + 9] = POTf(7) * .7;       //tom1 dry level
  var[ch][row + 10] = 0;                 //tom1 wet level


  tom_FM_env1.attack(var[ch][0]);              //tom1 wave FM env attack
  tom_FM_env1.decay(var[ch][1]);               //tom1 wave FM env decay
  tom_FM_env1.shape(var[ch][2]);               //tom1 wave FM env shape
  tom_AM_env1.attack(var[ch][3]);              //tom1 wave AM env attach
  tom_AM_env1.decay(var[ch][4]);               //tom1 wave AM env decay
  tom_AM_env1.shape(var[ch][5]);               //tom1 wave AM enc shape
  tom_wave_1.frequency(var[ch][6]);            //tom1 wave freq
  tom_wave_1.frequencyModulation(var[ch][7]);  //tom1 wave mod
  mixerB.gain(0, var[ch][9]);                  //tom1 dry level

  tom_FM_env2.attack(var[ch][row + 0]);              //tom1 wave FM env attack
  tom_FM_env2.decay(var[ch][row + 1]);               //tom1 wave FM env decay
  tom_FM_env2.shape(var[ch][row + 2]);               //tom1 wave FM env shape
  tom_AM_env2.attack(var[ch][row + 3]);              //tom1 wave AM env attach
  tom_AM_env2.decay(var[ch][row + 4]);               //tom1 wave AM env decay
  tom_AM_env2.shape(var[ch][row + 5]);               //tom1 wave AM enc shape
  tom_wave_2.frequency(var[ch][row + 6]);            //tom1 wave freq
  tom_wave_2.frequencyModulation(var[ch][row + 7]);  //tom1 wave mod
  mixerB.gain(1, var[ch][row + 9]);                  //tom1 level




  ch = 3;
  if (midiccd[ch] == 0) {
    var[ch][0] = 0.0000;             //zap wave FM env attack
    var[ch][1] = 0;                  //zap wave FM env decay
    var[ch][2] = 0;                  //zap wave FM env shape
    var[ch][3] = 22;                 //zap wave AM env attach
    var[ch][4] = 1380;               //zap wave AM env decay
    var[ch][5] = -1.0;               //zap wave AM enc shape
    var[ch][6] = 165.886;            //zap wave freq1
    var[ch][7] = 3.3;                //zap wave mod1
    var[ch][8] = var[ch][6] * 14.0;  //zap wave freq2
    var[ch][9] = .845;               //zap wave mod2
    var[ch][10] = 0;                 //zap FM mix env
    var[ch][11] = POTf(18) * 2;      //zap FM mix fb1
    var[ch][12] = 0;                 //zap FM mix fb2
    var[ch][13] = POTf(8) * .5;      //zap level
  }

  if (midiccd[ch] == 1) {
    var[ch][0] = ccf[ch][0] * 20.0;        //zap wave FM env attack
    var[ch][1] = ccf[ch][1] * 2500.0;      //zap wave FM env decay
    var[ch][2] = (ccf[ch][2] * 2.5) - 2;   //zap wave FM env shape
    var[ch][3] = ccf[ch][3] * 200.0;       //zap wave AM env attach
    var[ch][4] = ccf[ch][4] * 2500.0;      //zap wave AM env decay
    var[ch][5] = (ccf[ch][5] * 2.5) - 2;   //zap wave AM enc shape
    var[ch][7] = ccf[ch][7] * 8.0;         //zap wave mod
    var[ch][8] = ccf[ch][8] * 3000;        //zap wave freq2
    var[ch][6] = ccf[ch][6] * var[ch][8];  //zap wave freq

    var[ch][9] = ccf[ch][9] * 8.0;  //zap wave mod
    var[ch][10] = ccf[ch][10];      //zap FM mix env
    var[ch][11] = ccf[ch][11];      //zap FM mix fb1
    var[ch][12] = ccf[ch][12];      //zap FM mix fb2

    var[ch][13] = ccf[ch][13];  //zap  level
  }

  zap_FM_env1.attack(var[ch][0]);             //zap wave FM env attack
  zap_FM_env1.decay(var[ch][1]);              //zap wave FM env decay
  zap_FM_env1.shape(var[ch][2]);              //zap wave FM env shape
  zap_AM_env1.attack(var[ch][3]);             //zap wave AM env attach
  zap_AM_env1.decay(var[ch][4]);              //zap wave AM env decay
  zap_AM_env1.shape(var[ch][5]);              //zap wave AM enc shape
  zap_wave1.frequency(var[ch][6]);            //zap wave freq
  zap_wave1.frequencyModulation(var[ch][7]);  //zap wave mod
  zap_wave2.frequency(var[ch][8]);            //zap wave freq
  zap_wave2.frequencyModulation(var[ch][9]);  //zap wave mod
  zap_FM_mix.gain(0, var[ch][10]);            //zap FM mix env
  zap_FM_mix.gain(1, var[ch][11]);            //zap FM mix fb1
  zap_FM_mix.gain(2, var[ch][12]);            //zap FM mix fb2
  mixerB.gain(2, var[ch][13]);                //zap level

  ch = 7;
  if (midiccd[ch] == 0) {
    var[ch][0] = 32;                            //bass wave AM env attack
    var[ch][1] = 52;                            //D
    var[ch][2] = .733;                          //S
    var[ch][3] = 261;                           //R
    var[ch][4] = 15;                            //Bass CUT A
    var[ch][5] = 38;                            //D
    var[ch][6] = .5;                            //S
    var[ch][7] = 160;                           //R
    var[ch][8] = -.07;                          //env shape
    var[ch][9] = 1.18;                          //mod
    var[ch][10] = bass_freq * POTf(38) * 32.0;  //Cut
    //var[ch][10] = 1000.0;  //Cut
    var[ch][11] = .2;  //res
    var[ch][12] = 1;   //drive

    //var[ch][13] = bass_freq / 16.0;       //octave
    //var[ch][14] = var[ch][row + 0] * .5;  //detune
    var[ch][15] = .8;  //lvl1
    var[ch][16] = 0;  //lvl2
  }
  if (midiccd[ch] == 1) {
    var[ch][0] = ccf[ch][0] * 250.0;
    var[ch][1] = ccf[ch][1] * 250.0;
    var[ch][2] = ccf[ch][2];
    var[ch][3] = ccf[ch][3] * 1000.0;
    var[ch][4] = ccf[ch][4] * 250.0;
    var[ch][5] = ccf[ch][5] * 250.0;
    var[ch][6] = ccf[ch][6];
    var[ch][7] = ccf[ch][7] * 1000.0;
    var[ch][8] = ccf[ch][8] * -1.5;
    var[ch][9] = ccf[ch][9] * 2.0;
    var[ch][10] = ccf[ch][10] * .5 * bass_freq;
    var[ch][11] = ccf[ch][11];
    var[ch][12] = 1 + (ccf[ch][12]);


    int b1 = byte((ccf[ch][13]) * 6.0) + 1;
    int div1 = pow(2, b1);
    int b2 = byte((ccf[ch][14]) * 6.0) + 1;
    int div2 = pow(2, b2);
    var[ch][13] = bass_freq / float(div1);
    var[ch][14] = bass_freq / float(div2);
    var[ch][15] = ccf[ch][15];
    var[ch][16] = ccf[ch][16];
  }

  bass_AM_env.attack(var[ch][0]);
  bass_AM_env.decay(var[ch][1]);
  bass_AM_env.sustain(var[ch][2]);
  bass_AM_env.release(var[ch][3]);
  bass_CUT_env1.attack(var[ch][4]);
  bass_CUT_env1.decay(var[ch][5]);
  bass_CUT_env1.sustain(var[ch][6]);
  bass_CUT_env1.release(var[ch][7]);
  bass_AM_env.shape(var[ch][8]);
  bass_CUT_env1.shape(var[ch][8]);
  bass_ladder.octaveControl(var[ch][9]);
  bass_ladder.frequency(var[ch][10]);
  bass_ladder.resonance(var[ch][11]);
  bass_ladder.inputDrive(var[ch][12]);
  //bass_wave1.frequency(var[ch][13]);
  //bass_wave2.frequency(var[ch][14]);
  bass_wave_mix.gain(0, var[ch][15]);
  bass_wave_mix.gain(1, var[ch][16]);
  mixerB.gain(3, POTf(28) * 1.3);
}