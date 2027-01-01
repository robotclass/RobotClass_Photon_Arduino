/*!
 *  @file RobotClass_Photon.cpp
 *  Библиотека для управления дисплейным модулем Фотон RobotClass
 *  Автор: Олег Евсегнеев, 2023.
 *  e-mail: oleg.evsegneev@gmail.com
 */
#include "RobotClass_Photon.h"


RobotClass_Photon::~RobotClass_Photon() {
    for (size_t i=0; i<total; ++i) delete elements[i];
    delete[] elements;
}

void RobotClass_Photon::begin(TwoWire *wire, uint8_t addr) {
    PhHardware::begin(wire,addr);
}

void RobotClass_Photon::begin(Stream *serial) {
    PhHardware::begin(serial);
}

void RobotClass_Photon::beginDebug(Stream *serial) {
    PhHardware::beginDebug(serial);
}

PhElement& RobotClass_Photon::registerElement(uint8_t pid, uint16_t id, uint8_t type, uint8_t touch) {
    PhElement **next = new PhElement*[total+1];
    for (size_t i=0; i<total; ++i) next[i] = elements[i];
    delete[] elements;
    elements = next;
    elements[total] = new PhElement(this,pid,id,type,touch);
    return *elements[total++];
}

PhElement *RobotClass_Photon::find(uint16_t id) {
    for (size_t i=0; i<total; ++i)
        if (elements[i]->_pid == _page && elements[i]->_id == id) return elements[i];
    return nullptr;
}

bool RobotClass_Photon::hasNumber(uint16_t id) {
    PhElement *el = find(id);
    return el && el->hasNumber();
}

void RobotClass_Photon::queueEvent(const uint8_t *p) {
    PhElement *el = find(p[1] | (uint16_t(p[2]) << 8));
    if (!el || !el->_touch) return;
    if (count == 4) {
        head = (head+1)%4;
        --count;
    }
    Event &event = events[(head+count++)%4];
    event.element = el;
    event.code = p[0];
    event.value[0] = 0;
    if (p[0] == CMD_INPUT) {
        memcpy(event.value,p+4,p[3]);
        event.value[p[3]] = 0;
    } else if (p[0] == CMD_EVENT_PUSH && el->hasNumber()) {
        utoa(p[3] | (uint16_t(p[4]) << 8),event.value,10);
    }
}

void RobotClass_Photon::handle() {
    poll();
    for (uint8_t n=count; n && count; --n) {
        Event &event = events[head];
        PhElement *el = event.element;
        el->lastValue = event.value;
        PhTouchEventCb callback = event.code == CMD_EVENT_POP ? el->_cb_pop : el->_cb_push;
        head = (head+1)%4;
        --count;
        if (callback) callback();
    }
}

uint8_t RobotClass_Photon::setPage(uint8_t page) {
    char text[6];
    snprintf(text,sizeof(text),"%03u.p",unsigned(page));
    uint8_t cmd[] = {CMD_SET_PAGE,page};
    if (!(isUART() ? writeCommandUART(text) : writeCommandI2C(cmd,2))) return 0;
    _page = page;
    return 1;
}

uint8_t RobotClass_Photon::setBacklight(uint8_t brightness) {
    char text[7];
    snprintf(text,sizeof(text),"%03u.bl",unsigned(brightness));
    uint8_t cmd[] = {CMD_SET_BL,brightness};
    return isUART() ? writeCommandUART(text) : writeCommandI2C(cmd,2);
}

bool RobotClass_Photon::query(uint8_t cmd, uint16_t *value) {
    if (!value) return false;
    if (isUART()) {
        if (cmd == CMD_GET_PAGE) return exchange("page",CMD_PAGE,value);
        return exchange("version",CMD_VERSION,value);
    }
    uint8_t data[2];
    if (!readCommandI2C(&cmd,1,data,2)) return false;
    *value = data[0] | (uint16_t(data[1]) << 8);
    return true;
}

uint8_t RobotClass_Photon::getPage(uint16_t *value) {
    if (!query(CMD_GET_PAGE,value)) return 0;
    _page = *value;
    return 1;
}

uint8_t RobotClass_Photon::getVersion(uint16_t *value) {
    return query(CMD_GET_VERSION,value);
}

uint8_t RobotClass_Photon::reset() {
    uint8_t cmd = CMD_RESET;
    return isUART() ? exchange("reset",0) : writeCommandI2C(&cmd,1);
}
