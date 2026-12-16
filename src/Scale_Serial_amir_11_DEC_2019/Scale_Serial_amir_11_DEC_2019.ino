
// 11 Dec 2019 Version with automatic compensation of Tara during setup 
// for scale and wing exhibit / Leonardo 
// read XH711, connected to 4 50Kg humen boady sensors/strain gauge (huff bridge connected)
// and send to to Python code 
// see 


#include "HX711_amir.h"

// HX711.DOUT	- pin #A5 original was #A1
// HX711.PD_SCK	- pin #A4 origianl was #A0

HX711 scale(A5, A4);		// for Arduino pro-mini, take care A5 and A6 ar analog only, parameter "gain" is ommited; the default value 128 is used by the library
long tara  = 0 ; // only for Oct 2019 problem
bool tara_ok = false; // false if the HX711 was missing at startup

void setup() {

//  Serial.begin(115200);
 Serial.begin(57600);
  delay (500);// wait 0.5 sec for stabilize
  int good = 0;
  for (int i = 0; i <= 9; i++) {
    long r = scale.read();
    if (scale.connected()) {
      tara = tara + r;
      good++;
    }
    delay (10);
    }
  if (good > 0) {
    tara = tara/good ; //average tara (only from real readings)
    tara_ok = true;
  }
//  scale.tare();                // reset the scale to 0
//  scale.set_scale(2280.f);                      // this value is obtained by calibrating the scale with known weights; see the README for details
//  scale.tare();				        // reset the scale to 0
  
}

long raw_weight = 100;

void loop() {

//  weight = scale.get_value();//read one scale and shift (tara) measure 
raw_weight = scale.read();//read one raw measure (long, 3 byle original)
if (!scale.connected()) {
  // Arduino is alive but the HX711 is not answering - tell the Python code
  Serial.println (F("ERR:HX711"));
  return;
}
if (!tara_ok) {
  // HX711 was plugged in after startup: take its first reading as tara
  tara = raw_weight;
  tara_ok = true;
}
Serial.println (raw_weight-tara);
//  Serial.println (weight);
delay(1);

}
