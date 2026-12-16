import themidibus.*; //Import the library

MidiBus myBus; // The MidiBus

int bars = 40;
VScrollbar Vslider [];
int[] sval = new int[100];
int[] psval = new int[100];
String[] sp = new String[100];

color scrEdgdeCol = color(0, 0, 0);
color scrBgCol    = color(100, 100, 100);
color sliderColor = color(0, 150, 200);
color scrHoverCol = color(100, 200, 200);
color scrPressCol = color(100, 255, 255);

byte[] ccstore = new byte[200];
byte[] load = new byte[200];

RectButton rButton [];


Table table;
double save_time;
int chan=6;
float scale = .6; 
int spacer=85;

void setup() {
  //size(2200, 1200);
  size(1050, 700);
  frameRate(30);
  background(0);



  Vslider = new VScrollbar[bars];
  rButton = new RectButton[5];
  rButton[0] = new RectButton(10, int(1050*scale), 40, scrEdgdeCol, scrBgCol, scrHoverCol, scrPressCol);
  rButton[1] = new RectButton(int(90*scale), int(1050*scale), 40, scrEdgdeCol, scrBgCol, scrHoverCol, scrPressCol);
  rButton[2] = new RectButton(int(600*scale), int(1050*scale), 40, scrEdgdeCol, scrBgCol, scrHoverCol, scrPressCol);



  //  HScrollbar (int X_start, int Y_start, int bar_width, int bar_height, int loosiness,
  //color bar_outline, color bar_background, color slider_bg, color barHover, color slider_press) {
  for (int i=0; i<bars/2; i++) {
    int st =10+(i*int(spacer*scale));
    Vslider[i] = new VScrollbar(st, int(10*scale), int(50*scale), int(400*scale), 1, scrEdgdeCol, scrBgCol, sliderColor, scrHoverCol, scrPressCol);
  }
  int m=0;
  for (int i=bars/2; i<bars; i++) {
    int st =10+(m*int(spacer*scale));
    Vslider[i] = new VScrollbar(st, int(500*scale), int(50*scale), int(400*scale), 1, scrEdgdeCol, scrBgCol, sliderColor, scrHoverCol, scrPressCol);
    m++;
  }

  byte b[] = loadBytes("b.dat");
  int len=b.length;
  if (len<60) {
    len=60;
  }


  table = loadTable("3.csv", "header");
  for (int i=0; i<bars; i++) {
    float temp1 = table.getFloat(i, chan);
    Vslider[i].setValue(temp1);
  }  

  MidiBus.list(); // List all available Midi devices on STDOUT. This will show each device's index and name.

  myBus = new MidiBus(this, 1, 4); // Create a new MidiBus with no input device and the default Java Sound Synthesizer as the output device.
}

void draw() {
  background(0, 0, 0);
  fill(255, 255, 255);

  byte chg=0;

  if (rButton[0].clicked() == true) {
    chan--;
    chg=1;
  }

  if (rButton[1].clicked() == true) {
    chan++;
    chg=1;
  }

  if (chan<2) {
    chan=7;
  }
  if (chan>7) {
    chan=2;
  }

  rButton[0].update();
  rButton[0].display();

  rButton[1].update();
  rButton[1].display();

  rButton[2].update();
  rButton[2].display();

  if (rButton[2].clicked() == true) {
    for (int i=0; i<bars; i++) {
      Vslider[i].setValue(1);
    }
  }

  if (chg==1) {
    table = loadTable("3.csv", "header");
    for (int i=0; i<bars; i++) {
      float temp1 = table.getFloat(i, chan);
      Vslider[i].setValue(temp1);
    }
  }

  textSize(24);
  text(chan, int(300*scale), int(1070*scale));



  textSize(int(24*scale));
  int xo=10;
  int spacing =int(spacer*scale);
  int ypos = int(450*scale);




  if (chan==6 ) {

    text("KICK", int(460*scale), int(1070*scale));

    sp[0]="FM A";
    sp[1]="FM D";
    sp[2]="FM Sh";
    sp[3]="AM A";
    sp[4]="AM D";
    sp[5]="AM Sh";
    sp[6]="FREQ";
    sp[7]="MOD";
    sp[8]="pre\nlvl ";
    sp[9]="DRY";
    sp[10]="WET";

    for (int j=0; j<10; j++) {
      text(sp[j], xo+(spacing*j), ypos);
    }
  }


  if (chan==7 ) {

    text("BASS", int(460*scale), int(1070*scale));


    text("A\n wave", xo+(spacing*0), ypos);
    text("D", xo+(spacing*1), ypos);
    text("S", xo+(spacing*2), ypos);
    text("R", xo+(spacing*3), ypos);
    text("A\n cut", xo+(spacing*4), ypos);
    text("D", xo+(spacing*5), ypos);
    text("S", xo+(spacing*6), ypos);
    text("R", xo+(spacing*7), ypos);
    text("shape", xo+(spacing*8), ypos);
    text("MOD", xo+(spacing*9), ypos);
    text("cut", xo+(spacing*10), ypos);
    text("res", xo+(spacing*11), ypos);
    text("drive", xo+(spacing*12), ypos);
    text("freq1", xo+(spacing*13), ypos);
    text("freq2", xo+(spacing*14), ypos);
    text("lvl 1", xo+(spacing*15), ypos);
    text("lvl 2", xo+(spacing*16), ypos);
   
  }


  if (chan==2 ) {

    text("HATS", int(460*scale), int(1070*scale));


    text("W A\nHAT 1", xo+(spacing*0), ypos);
    text("W D", xo+(spacing*1), ypos);
    text("W Sh", xo+(spacing*2), ypos);
    text("W LP", xo+(spacing*3), ypos);
    text("LP r", xo+(spacing*4), ypos);
    text("W HP", xo+(spacing*5), ypos);
    text("HP r", xo+(spacing*6), ypos);
    text("WAVE\nLVL", xo+(spacing*7), ypos);
    text("N A", xo+(spacing*9), ypos);
    text("N D", xo+(spacing*10), ypos);
    text("N S", xo+(spacing*11), ypos);
    text("N LP", xo+(spacing*12), ypos);
    text("LP r", xo+(spacing*13), ypos);
    text("N HP", xo+(spacing*14), ypos);
    text("HP r", xo+(spacing*15), ypos);
    text("noise\nLVL", xo+(spacing*16), ypos);
    ypos =int(950*scale);
    text("W A\nHAT 2", xo+(spacing*0), ypos);
    text("W D", xo+(spacing*1), ypos);
    text("W Sh", xo+(spacing*2), ypos);
    text("W LP", xo+(spacing*3), ypos);
    text("LP r", xo+(spacing*4), ypos);
    text("W HP", xo+(spacing*5), ypos);
    text("HP r", xo+(spacing*6), ypos);
    text("WAVE\nLVL", xo+(spacing*7), ypos);
    text("N A", xo+(spacing*8), ypos);
    text("N D", xo+(spacing*9), ypos);
    text("N S", xo+(spacing*10), ypos);
    text("N LP", xo+(spacing*11), ypos);
    text("LP r", xo+(spacing*12), ypos);
    text("N HP", xo+(spacing*13), ypos);
    text("HP r", xo+(spacing*14), ypos);
    text("noise\nLVL", xo+(spacing*15), ypos);
  }

  if (chan==3 ) {
    text("ZAP", int(460*scale), int(1070*scale));

    text("FM", xo, ypos);
    text("FM D", xo+(spacing), ypos);
    text("FM Sh", xo+(spacing*2), ypos);
    text("AM A", xo+(spacing*3), ypos);
    text("AM D", xo+(spacing*4), ypos);
    text("AM Sh", xo+(spacing*5), ypos);
    text("FREQ1", xo+(spacing*6), ypos);
    text("MOD", xo+(spacing*7), ypos);
    text("FREQ2", xo+(spacing*8), ypos);
    text("MOD", xo+(spacing*9), ypos);
    text("ENV\nFB", xo+(spacing*10), ypos);
    text("W1\nFB", xo+(spacing*11), ypos);
    text("W2\nFB", xo+(spacing*12), ypos);
    text("LVL", xo+(spacing*13), ypos);
  }

  if (chan==4) {

    text("SNARE", int(460*scale), int(1070*scale));

    text("FM A\nWAVE", xo, ypos);
    text("FM D", xo+(spacing), ypos);
    text("FM Sh", xo+(spacing*2), ypos);
    text("AM A", xo+(spacing*3), ypos);
    text("AM D", xo+(spacing*4), ypos);
    text("AM Sh", xo+(spacing*5), ypos);
    text("FREQ", xo+(spacing*6), ypos);
    text("MOD", xo+(spacing*7), ypos);
    text("LP", xo+(spacing*8), ypos);
    text("LP r", xo+(spacing*9), ypos);
    text("HP", xo+(spacing*10), ypos);
    text("HP r", xo+(spacing*11), ypos);
    text("WAVE\nLVL", xo+(spacing*12), ypos);

    ypos =int(950*scale);
    text("PINK\nLVL", xo, ypos);
    text("LP", xo+(spacing), ypos);
    text("LP r", xo+(spacing*2), ypos);

    text("HP", xo+(spacing*3), ypos);
    text("HP r", xo+(spacing*4), ypos);

    text("A", xo+(spacing*5), ypos);
    text("D", xo+(spacing*6), ypos);
    text("Sh", xo+(spacing*7), ypos);

    text("LVL", xo+(spacing*8), ypos);
  }


  if (chan==5) {

    text("TOMS", int(460*scale), int(1070*scale));


    text("FM A\nTOM1", xo+(spacing*0), ypos);
    text("FM D", xo+(spacing*1), ypos);
    text("FM Sh", xo+(spacing*2), ypos);

    text("AM A", xo+(spacing*3), ypos);
    text("AM D", xo+(spacing*4), ypos);
    text("AM Sh", xo+(spacing*5), ypos);

    text("FREQ", xo+(spacing*6), ypos);
    text("MOM", xo+(spacing*7), ypos);
    text("PRE\nLVL", xo+(spacing*8), ypos);
    text("WET", xo+(spacing*9), ypos);
    text("DRY", xo+(spacing*10), ypos);

    ypos =int(950*scale);
    text("FM A\nTOM2", xo+(spacing*0), ypos);
    text("FM D", xo+(spacing*1), ypos);
    text("FM Sh", xo+(spacing*2), ypos);

    text("AM A", xo+(spacing*3), ypos);
    text("AM D", xo+(spacing*4), ypos);
    text("AM Sh", xo+(spacing*5), ypos);

    text("FREQ", xo+(spacing*6), ypos);
    text("MOM", xo+(spacing*7), ypos);
    text("PRE\nLVL", xo+(spacing*8), ypos);
    text("WET", xo+(spacing*9), ypos);
    text("DRY", xo+(spacing*10), ypos);
  }


  if (chan==9) {

    text("TOMS", int(460*scale), int(1070*scale));


    text("FM A\nTOM1", xo+(spacing*0), ypos);
    text("FM D", xo+(spacing*1), ypos);
    text("FM Sh", xo+(spacing*2), ypos);

    text("AM A", xo+(spacing*3), ypos);
    text("AM D", xo+(spacing*4), ypos);
    text("AM Sh", xo+(spacing*5), ypos);

    text("FREQ", xo+(spacing*6), ypos);
    text("MOM", xo+(spacing*7), ypos);
    text("PRE\nLVL", xo+(spacing*8), ypos);
    text("WET", xo+(spacing*9), ypos);
    text("DRY", xo+(spacing*10), ypos);

    ypos =int(950*scale);
    text("FM A\nTOM2", xo+(spacing*0), ypos);
    text("FM D", xo+(spacing*1), ypos);
    text("FM Sh", xo+(spacing*2), ypos);

    text("AM A", xo+(spacing*3), ypos);
    text("AM D", xo+(spacing*4), ypos);
    text("AM Sh", xo+(spacing*5), ypos);

    text("FREQ", xo+(spacing*6), ypos);
    text("MOM", xo+(spacing*7), ypos);
    text("PRE\nLVL", xo+(spacing*8), ypos);
    text("WET", xo+(spacing*9), ypos);
    text("DRY", xo+(spacing*10), ypos);
  }

  for (int i=0; i<bars; i++) {

    Vslider[i].update();
    Vslider[i].display();
    psval[i]=sval[i];
    sval[i]=int((1.0-Vslider[i].value())*16383.0);
    if (millis()<2000) {
      psval[i]=sval[i];
    }

    byte temp_hi = byte(sval[i]>>7);
    byte temp_low = byte(sval[i] & 127);
    ccstore[i*2]=temp_hi;
    ccstore[(i*2)+1]=temp_low;

    if (psval[i]!=sval[i]) {

      myBus.sendControllerChange(chan-1, 125, 125);

      myBus.sendControllerChange(chan-1, ((i*2)), temp_hi);
      myBus.sendControllerChange(chan-1, ((i*2)+1), temp_low);
      save_time=millis(); 

      table.setFloat(i, chan, 1.0-(sval[i]/16383.0));
    }
  }

  if (millis()-save_time>200 && save_time>2000) {
    save_time=0;
    saveTable(table, "3.csv");
    println("saved");
  }
}


void delay(int time) {
  int current = millis();
  while (millis () < current+time) Thread.yield();
}
