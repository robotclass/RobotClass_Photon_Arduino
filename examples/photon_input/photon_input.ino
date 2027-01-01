#include <RobotClass_Photon.h>

RobotClass_Photon photon;
PhElement &field = photon.registerElement(0, 13, EL_INPUT, ENABLE_TOUCH);
PhElement &label = photon.registerElement(0, 1, EL_TEXT);

void onInput() {
    label.setValue(field.getValue());
}

void setup() {
    Serial.begin(PH_DEFAULT_BAUD);
    photon.begin(&Serial);
    field.attachPush(onInput);
    photon.setBacklight(180);
}

void loop() {
    photon.handle();
}
