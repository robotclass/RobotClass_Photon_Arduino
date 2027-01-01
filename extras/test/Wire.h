#pragma once
struct TwoWire:Stream {
    void beginTransmission(int){}
    int write(const uint8_t*b,int n){tx.assign((char*)b,n);return n;}
    int endTransmission(){return 0;}
    int requestFrom(int,int){return rx.size();}
};
extern TwoWire Wire;
