#include "RobotClass_Photon.h"

RobotClass_Photon photon;
PhElement& phtxt = photon.registerElement(0, 0, EL_TEXT);

int counter = 0;

void setup () {
    Serial.begin(PH_DEFAULT_BAUD);
    photon.begin(&Serial);
}

void loop () {
    phtxt.setValue(counter);
    counter++;
    delay(100);
}
