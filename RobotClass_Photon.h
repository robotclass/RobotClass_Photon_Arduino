#pragma once
#include "PhElement.h"

#define DISABLE_TOUCH 0
#define ENABLE_TOUCH 1

//class RobotClass_Photon;

class RobotClass_Photon: public PhHardware{
    public:
        RobotClass_Photon() = default;
        ~RobotClass_Photon();
        RobotClass_Photon(const RobotClass_Photon&) = delete;
        RobotClass_Photon& operator=(const RobotClass_Photon&) = delete;
        uint8_t setBacklight(uint8_t brightness);
        void begin( TwoWire *wire = &Wire, uint8_t addr = PH_DEFAULT_ADDR );
        void begin( Stream *serial );
        void beginDebug( Stream *serial );

        void handle();

        PhElement& registerElement( uint8_t pid, uint16_t id, uint8_t type, uint8_t touch = DISABLE_TOUCH );

        uint8_t setPage( uint8_t page );
        uint8_t getPage( uint16_t *value );
        uint8_t getVersion( uint16_t *value );
        uint8_t reset();

    private:
        struct Event {
            PhElement *element;
            uint8_t code;
            char value[65];
        };
        Event events[4];
        uint8_t head = 0, count = 0;
        PhElement **elements = nullptr;
        size_t total = 0;
        PhElement *find(uint16_t id);
        bool hasNumber(uint16_t id) override;
        void queueEvent(const uint8_t *packet) override;
        bool query(uint8_t cmd, uint16_t *value);
};
