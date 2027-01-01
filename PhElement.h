/*!
 *  @file RobotClass_PhButton.h
 *  Заголовок класса для работы с элементом
 *  Автор: Олег Евсегнеев, 2023.
 *  e-mail: oleg.evsegneev@gmail.com
 */
 
#ifndef __PHELEMENT_H__
#define __PHELEMENT_H__

#include "PhHardware.h"

typedef void (*PhTouchEventCb)();

enum PhElementType {
    EL_NONE, EL_TEXT, EL_BUTTON, EL_BAR, EL_GAUGE, EL_SWITCH, EL_IMAGE,
    EL_RECTANGLE, EL_IMAGEBUTTON, EL_CHART, EL_SLIDER, EL_KEYBOARD,
    EL_NUMPAD, EL_INPUT, EL_LIST, EL_SELECT, EL_TABS, EL_LINE, EL_CIRCLE,
    EL_ARROW, EL_STICK, EL_TERMINAL, EL_KNOB, EL_PAGER
};

class PhElement{
    friend class RobotClass_Photon;
    String lastValue;
    bool hasNumber() const;
    public:
        PhTouchEventCb _cb_push = nullptr;
        PhTouchEventCb _cb_pop = nullptr;

        PhElement( PhHardware* hw, uint8_t pid, uint16_t id, uint8_t type, uint8_t touch );
        const char *getValue() const { return lastValue.c_str(); }
        uint16_t getValue(char *buf, uint16_t len);
        uint8_t setValue(const char *buf);
        uint8_t setValue(int32_t v);
        uint8_t setValue(int16_t v) {return setValue((int32_t)v);};
        uint8_t setValue(int8_t v) {return setValue((int32_t)v);};
        uint8_t setValue(float v, uint8_t width = 4, uint8_t precision = 2);
        uint8_t setValue(double v, uint8_t width = 4, uint8_t precision = 2) {return setValue((float)v);};

        uint16_t getId();
        uint8_t getPid();
        uint8_t getTouch();
        uint8_t isTouch( uint8_t pid, uint16_t id );

        void attachPush( PhTouchEventCb push );
        void detachPush( void );
        void attachPop( PhTouchEventCb pop );
        void detachPop( void );
    private:
        PhHardware *_hw = NULL;

        uint8_t _touch = 0;
        uint8_t _type;
        uint8_t _pid;
        uint16_t _id;
};


#endif /* #ifndef __PHELEMENT_H__ */