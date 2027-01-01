#pragma once

#include <windows.h>
inline unsigned long millis(){ return GetTickCount(); }

struct Stream {
    std::string rx,tx;
    HANDLE port = INVALID_HANDLE_VALUE;
    ~Stream(){ if(port!=INVALID_HANDLE_VALUE) CloseHandle(port); }
    bool open(){
        port=CreateFileA("\\\\.\\COM12",GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,0,nullptr);
        if(port==INVALID_HANDLE_VALUE) return false;
        DCB d={};
        d.DCBlength=sizeof(d);
        if(!GetCommState(port,&d)) return false;
        d.BaudRate=115200;
        d.ByteSize=8;
        d.Parity=NOPARITY;
        d.StopBits=ONESTOPBIT;
        d.fDtrControl=DTR_CONTROL_ENABLE;
        d.fRtsControl=RTS_CONTROL_DISABLE;
        d.fOutxCtsFlow=d.fOutxDsrFlow=d.fOutX=d.fInX=0;
        COMMTIMEOUTS t={MAXDWORD,0,0,0,200};
        return SetCommState(port,&d) && SetCommTimeouts(port,&t);
    }
    int available(){
        COMSTAT status={};
        DWORD errors;
        return ClearCommError(port,&errors,&status) ? status.cbInQue : 0;
    }
    int read(){
        DWORD n=0;
        unsigned char b;
        return ReadFile(port,&b,1,&n,nullptr)&&n ? b : -1;
    }
    size_t print(const char *s){
        DWORD n=0;
        WriteFile(port,s,strlen(s),&n,nullptr);
        return n;
    }
    void println(const char*){}
};
