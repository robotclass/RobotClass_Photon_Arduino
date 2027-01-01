/*!
 *  @file PhHardware.cpp
 *  Реализация класса для работы с интерфейсом передачи данных на дисплейный модуль Фотон RobotClass
 *  Автор: Олег Евсегнеев, 2023.
 *  e-mail: oleg.evsegneev@gmail.com
 */
#include "PhHardware.h"

PhHardware::PhHardware(){
}

void PhHardware::begin( TwoWire *wire, uint8_t addr ){
    used = 0;
    _hwif = PH_HWIF_I2C;
    _wire = wire;
    _i2c_addr = addr;
}

void PhHardware::begin( Stream *serial ){
    used = 0;
    _hwif = PH_HWIF_UART;
    _serial = serial;
}

void PhHardware::beginDebug( Stream *serial ){
    _serial_debug = serial;
}

void PhHardware::printDebug( const char* msg ){
    if(_serial_debug != nullptr){
        _serial_debug->println(msg);
    }
}

uint8_t PhHardware::isDebug(){
    return _serial_debug != nullptr;
}

uint8_t PhHardware::isUART(){
    return _hwif == PH_HWIF_UART;
}

uint8_t PhHardware::isI2C(){
    return _hwif == PH_HWIF_I2C;
}


static uint16_t little16(const uint8_t *p) {
    return p[0] | (uint16_t(p[1]) << 8);
}

// Keep partial frames between loop() calls. Events can precede a command reply.
bool PhHardware::receive() {
    if (!_serial || !_serial->available()) return false;
    int byte = _serial->read();
    if (byte < 0) return false;
    uint32_t now = millis();
    if (now - lastByte > 100) used = 0;
    lastByte = now;
    if (used < 2 && byte != 0xff) {
        used = 0;
        return false;
    }
    if (used == 2 && byte == 0xff) return false;
    frame[used++] = byte;
    if (used < 3) return false;
    switch (frame[2]) {
        case CMD_EVENT_PUSH:
        case CMD_EVENT_POP:
            if (used < 5) return false;
            if (frame[2] == CMD_EVENT_PUSH && used < 7 && hasNumber(little16(frame+3)))
                return false;
            queueEvent(frame+2);
            used = 0;
            return false;
        case CMD_INPUT:
            if (used < 6) return false;
            if (frame[5] <= 64) {
                if (used < 6 + frame[5]) return false;
                queueEvent(frame+2);
            }
            used = 0;
            return false;
        case CMD_VERSION:
        case CMD_PAGE:
            if (used < 5) return false;
            break;
        case CMD_ACK:
        case CMD_ERR_ITEM_N:
        case CMD_ERR_PAGE_N:
            break;
        default:
            used = 0;
            return false;
    }
    used = 0;
    return true;
}

void PhHardware::poll() {
    if (isUART() && _serial) {
        for (int i=0; i<256 && _serial->available(); ++i) receive();
    } else if (isI2C()) {
#if !defined(BUFFER_LENGTH) || BUFFER_LENGTH >= 68
        uint8_t cmd = CMD_GET_INPUT, data[68];
        if (readCommandI2C(&cmd,1,data,sizeof(data)) && data[0]==CMD_INPUT && data[3]<=64)
            queueEvent(data);
#endif
    }
}

bool PhHardware::exchange(const char *command, uint8_t expected, uint16_t *value) {
    if (!_serial || !command) return false;
    poll();
    if (_serial->print(command) != strlen(command)) return false;
    if (!expected) return true; // reset reboots without ACK
    uint32_t start = millis();
    while (uint32_t(millis()-start) < 100) {
        if (!receive()) continue;
        if (frame[2] == CMD_ERR_ITEM_N || frame[2] == CMD_ERR_PAGE_N) return false;
        if (frame[2] != expected) continue;
        if (value) *value = little16(frame+3);
        return true;
    }
    return false;
}

uint8_t PhHardware::writeCommandUART(const char *command) {
    return exchange(command,CMD_ACK);
}

uint8_t PhHardware::writeCommandI2C(const uint8_t *buf, uint8_t size) {
    if (!_wire || !buf || !size) return 0;
#ifdef BUFFER_LENGTH
    if (size > BUFFER_LENGTH) return 0;
#endif
    _wire->beginTransmission(_i2c_addr);
    size_t written = _wire->write(buf,size);
    _status = _wire->endTransmission();
    return written == size && !_status;
}

uint8_t PhHardware::readCommandI2C(const uint8_t *buf, uint8_t size, uint8_t *data, uint8_t count) {
    if (!data || !writeCommandI2C(buf,size)) return 0;
    if (_wire->requestFrom(_i2c_addr,count) != count) return 0;
    for (uint8_t i=0; i<count; ++i) {
        int byte = _wire->read();
        if (byte < 0) return 0;
        data[i] = byte;
    }
    return 1;
}
