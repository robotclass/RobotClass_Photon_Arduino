#include "RobotClass_Photon.h"

byte counter = 0;

RobotClass_Photon photon;
PhElement& phtxt = photon.registerElement(0, 0, EL_TEXT);
PhElement& phbtn = photon.registerElement(0, 1, EL_BUTTON, ENABLE_TOUCH);

void callbackBtn(){
    char str[4];
    sprintf(str, "%02d", counter);
    if( phtxt.setValue( str )){
        counter++;
    }
}

void setup () {
    phbtn.attachPush( callbackBtn );
    Serial.begin(PH_DEFAULT_BAUD);
    photon.begin(&Serial);
}

void loop () {
    photon.handle();
}
