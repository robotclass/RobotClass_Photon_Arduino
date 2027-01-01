#include "RobotClass_Photon.h"

byte ledPin = 13;

RobotClass_Photon photon;
PhElement& phtxt = photon.registerElement(0, 0, EL_TEXT);
PhElement& phbtn = photon.registerElement(0, 1, EL_BUTTON, ENABLE_TOUCH);

void callbackBtn(){
    digitalWrite( ledPin, HIGH );
    delay(50);
    digitalWrite( ledPin, LOW );
    delay(50);
}

void setup () {
    pinMode(ledPin, OUTPUT);
  
    phbtn.attachPush( callbackBtn );
    Serial.begin(PH_DEFAULT_BAUD);
    photon.begin(&Serial);
}

void loop () {
    photon.handle();
}
