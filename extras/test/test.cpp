#include "RobotClass_Photon.h"
#include <cassert>
TwoWire Wire;
int calls;
void cb(){calls++;}

int main(){
    RobotClass_Photon ph;
    Stream s;
    ph.begin(&s);
    auto &slider=ph.registerElement(0,300,EL_SLIDER,1);
    auto &input=ph.registerElement(0,1,EL_INPUT,1);
    slider.attachPush(cb);
    input.attachPush(cb);
    s.rx="\xff\xff\xa1\x2c";
    ph.handle();
    s.reply=std::string("\1\xff\xff\xff\xff\xa4\x0a\0",8);
    uint16_t v;
    assert(ph.getVersion(&v)&&v==10);
    ph.handle();
    assert(calls==1 && !strcmp(slider.getValue(),"65535"));
    s.reply=std::string("\xff\xff\xa5\1\0\4\xd0\x94\xd0\xb0\xff\xff\xa0",13);
    assert(ph.setBacklight(5)&&s.tx=="005.bl");
    ph.handle();
    assert(calls==2&&strlen(input.getValue())==4);
    s.reply="\xff\xff\xb0";
    assert(!ph.setPage(3));
    ph.begin(&Wire);
    Wire.rx=std::string("\xa5\1\0\2ok",6);
    Wire.rx.resize(68);
    ph.handle();
    assert(calls==3&&!strcmp(input.getValue(),"ok"));
    assert(input.setValue("abc")&&Wire.tx==std::string("\xc2\1abc\0",6));
    assert(!slider.setValue("1"));
    puts("OK");
}
