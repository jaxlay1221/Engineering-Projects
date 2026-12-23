#include "HX711.h"
#include <Servo.h>

const int DOUT_PIN = 3;
const int SCK_PIN = 2;

Servo prop;
HX711 scale;

unsigned long start = 0;
int throttleUs = 1000;
unsigned long t0 = 0;
float grams = 0;


void logLine() {
  Serial.print(millis() - start);
  Serial.print(",");
  Serial.print(throttleUs);
  Serial.print(",");
  Serial.println(grams);
}

bool holdStep(unsigned long ms){
  t0 = millis();
  float total = 0;
  float reading = 0;
  int count = 0;
  while (millis() - t0 < ms){
    if (Serial.available() && Serial.read() == 'k'){
    prop.writeMicroseconds(1000);
    throttleUs = 1000;
    Serial.print("Killed");
    return false;
  }
  if (millis() - t0 >= 2000 && scale.is_ready()){
  reading = scale.get_units();
  total = total + reading;
  count += 1;
  }
  }
  grams = total/count;
  return true;
  }




void setup() {
  Serial. begin(115200);
  Serial.println("Taring");
  scale.begin(DOUT_PIN, SCK_PIN);
  scale.tare(20);
  Serial.println("Tare is finished, press t to re-tare, k to hill, s to run the trial, w to print the weight, and a number between 1000 and 2000 to change motor throttle");
  prop.attach(9);
  prop.writeMicroseconds(1000);
  scale.set_scale(383);
  delay(3000);
}

void loop() {
if (Serial.available()){
  char c = Serial.peek();
  if (c == 't'){
    Serial.read();
    scale.tare(20);
    Serial.println("re-tare finished");
  }
  else if (c =='k'){
    Serial.read();
    throttleUs = 1000;
    prop.writeMicroseconds(throttleUs);
    Serial.println("killed");
  }
  else if (c == 's'){
    Serial.read();
    start = millis();
    Serial.println("Time_ms,Throttle_us,grams");
    bool ok = true;

    for (throttleUs = 1100; throttleUs <= 2000; throttleUs += 100){
      prop.writeMicroseconds(throttleUs);
      if (!holdStep(4000)){ ok = false; break;}
      logLine();
    }
    if (ok){
    for (throttleUs = 2000; throttleUs >= 1000; throttleUs -= 250){
      prop.writeMicroseconds(throttleUs);
      if (!holdStep(4000)) break;
      logLine();
    }
    }
    throttleUs = 1000;
    prop.writeMicroseconds(1000);
    Serial.println("Trial Finished");
  }
  else if (isDigit(c)){
    int us = Serial.parseInt();
    if (us >= 1000 && us <= 2000){
      throttleUs = us;
      prop.writeMicroseconds(throttleUs);
    }
  }
  else if ( c == 'w'){
    Serial.read();
    Serial.println(scale.get_units(10));
  }

  else {
    Serial.read();
  }
}
}


