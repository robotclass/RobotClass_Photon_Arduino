#pragma once
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#define constrain(x,a,b) ((x)<(a)?(a):(x)>(b)?(b):(x))
inline void dtostrf(float v,int w,int p,char* b){sprintf(b,"%*.*f",w,p,v);}
#ifdef PHOTON_COM_TEST
#include "com.h"
#else
inline unsigned long millis(){static unsigned t;return t++/100;}
#endif
struct String:std::string {
    using std::string::operator=;
    bool reserve(unsigned n){std::string::reserve(n);return true;}
    void toCharArray(char*b,int n){snprintf(b,n,"%s",c_str());}
};
#ifndef PHOTON_COM_TEST
struct Stream {
    std::string rx,tx,reply;
    int available(){return rx.size();}
    int read(){int c=(unsigned char)rx.front();rx.erase(0,1);return c;}
    size_t print(const char*s){tx=s;rx+=reply;return tx.size();}
    void println(const char*){}
};
#endif
inline void utoa(unsigned v,char *buf,int){sprintf(buf,"%u",v);}
