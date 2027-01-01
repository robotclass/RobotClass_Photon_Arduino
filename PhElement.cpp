/*!
 *  @file RobotClass_PhButton.cpp
 *  Реализация класса для работы с элементом
 *  Автор: Олег Евсегнеев, 2023.
 *  e-mail: oleg.evsegneev@gmail.com
 */
 
#include "PhElement.h"

PhElement::PhElement( PhHardware* hw, uint8_t pid, uint16_t id, uint8_t type, uint8_t touch ){
    _hw = hw;
    _touch = touch;
    _id = id;
    _pid = pid;
    _type = type;
}

bool PhElement::hasNumber() const {
    return _type == EL_SLIDER || _type == EL_KEYBOARD || _type == EL_NUMPAD ||
           (_type >= EL_LIST && _type <= EL_TABS) || _type == EL_STICK || _type == EL_KNOB;
}

uint16_t PhElement::getValue(char *buf, uint16_t len) {
    if (!buf || !len) return 0;
    lastValue.toCharArray(buf,len);
    return strlen(buf);
}

uint8_t PhElement::setValue(const char *text) {
    if (!text) return 0;
    size_t n = strlen(text);
    if (_hw->isUART()) {
        if (_id > 999 || n > 255 || (_type == EL_INPUT && n > 64) ||
            strpbrk(text,"\"\r\n")) return 0;
        char prefix[8];
        snprintf(prefix,sizeof(prefix),"%03u.v=\"",unsigned(_id));
        String cmd;
        if (!cmd.reserve(n+8)) return 0;
        cmd += prefix;
        cmd += text;
        cmd += '"';
        return _hw->writeCommandUART(cmd.c_str());
    }
    if (_id > 255 || n > 32) return 0;
    uint8_t cmd[35] = {CMD_SET_STR,uint8_t(_id)};
    memcpy(cmd+2,text,n);
    return _hw->writeCommandI2C(cmd,n+3);
}

uint8_t PhElement::setValue(int32_t v) {
    if (_hw->isUART() || _type == EL_TERMINAL) {
        char buf[12];
        ltoa(v,buf,10);
        return setValue(buf);
    }
    if (_id > 255) return 0;
    uint8_t cmd[6] = {CMD_SET_INT,uint8_t(_id)};
    for (int i=0; i<4; ++i) cmd[i+2] = uint32_t(v) >> (8*i);
    return _hw->writeCommandI2C(cmd,sizeof(cmd));
}

uint8_t PhElement::setValue(float v, uint8_t width, uint8_t precision) {
    uint8_t p = constrain(precision,1,8);
    uint8_t w = constrain(width,3,16);
    if (_hw->isUART() || _type == EL_TERMINAL) {
        char buf[52];
        dtostrf(v,w,p,buf);
        return setValue(buf);
    }
    if (_id > 255) return 0;
    uint8_t cmd[8] = {CMD_SET_FLOAT,uint8_t(_id),w,p};
    memcpy(cmd+4,&v,4);
    return _hw->writeCommandI2C(cmd,sizeof(cmd));
}

uint16_t PhElement::getId(){
    _hw->printDebug("el get id");
    return _id;
}

uint8_t PhElement::getPid(){
    return _pid;
}

uint8_t PhElement::getTouch(){
    return _touch;
}

uint8_t PhElement::isTouch( uint8_t pid, uint16_t id ){
    return _touch && _pid == pid && _id == id;
}

void PhElement::attachPush( PhTouchEventCb push ){
    _cb_push = push;
}

void PhElement::detachPush( void ){
    _cb_push = NULL;
}

void PhElement::attachPop( PhTouchEventCb pop ){
    _cb_pop = pop;
}

void PhElement::detachPop( void ){
    _cb_pop = NULL;    
}
