// Windows, COM12, cloud-28-touch.bin (factory values).
#include "RobotClass_Photon.h"
TwoWire Wire;
int checks, failures, touches;
PhElement *slider;
void touched(){
    ++touches;
    printf("Slider event %s\n",slider->getValue());
}
bool check(bool ok,const char *name){
    ++checks;
    if(!ok) ++failures;
    printf("%s %s\n",ok?"PASS":"FAIL",name);
    return ok;
}

int main(int argc,char**argv){
    Stream usb;
    if(!usb.open()){printf("COM12 error %lu\n",GetLastError());return 2;}
    Sleep(300);
    RobotClass_Photon ph;
    ph.begin(&usb);
    uint16_t version=0,page=99;
    if(!check(ph.getVersion(&version)&&version==10,"version 1.0") ||
       !check(ph.getPage(&page)&&page==0,"start page 0")) return 2;
    slider=&ph.registerElement(0,9,EL_SLIDER,ENABLE_TOUCH);
    slider->attachPush(touched);
    if(argc==2 && !strcmp(argv[1],"touch")){
        DWORD start=millis();
        while(millis()-start<30000){
            ph.handle();
            Sleep(1);
        }
        if(touches && check(ph.getPage(&page)&&page==0,"still on page 0")){
            check(slider->setValue(65),"restore slider");
            check(ph.registerElement(0,5,EL_GAUGE).setValue(65),"restore linked gauge");
        }
        check(touches>0,"slider callback");
        return failures?1:0;
    }
    check(!ph.setPage(6),"invalid page");
    check(ph.getPage(&page)&&page==0,"page unchanged");
    check(!ph.registerElement(0,99,EL_TEXT).setValue("test"),"invalid item");
    check(ph.setBacklight(180),"backlight 180");
    Sleep(250);
    check(ph.setBacklight(255),"backlight 255");
    struct Sample {int page,id,type;const char *test,*original;};
    Sample cases[]={
        {0,5,EL_GAUGE,"22","65"},{0,6,EL_KNOB,"80","35"},
        {0,7,EL_TEXT,"Тест","Скорость"},{0,9,EL_SLIDER,"30","65"},
        {1,5,EL_TABS,"1","0"},{1,6,EL_LIST,"1","0"},{1,7,EL_SELECT,"1","0"},
        {1,10,EL_BUTTON,"OK","Применить настройки"},
        {3,5,EL_INPUT,"Фотон","Имя"},{3,6,EL_INPUT,"-12","123"},
        {3,7,EL_INPUT,"9.75","45.6"},{3,8,EL_INPUT,"abc",""},
        {5,6,EL_BAR,"31","72"},{5,7,EL_SLIDER,"31","72"},{5,9,EL_BAR,"95","58"}
    };
    for(int p=0;p<6;++p){
        printf("Page %d\n",p);
        if(!check(ph.setPage(p),"setPage")) continue;
        Sleep(300);
        if(!check(ph.getPage(&page)&&page==p,"getPage")) continue;
        for(auto &c:cases){
            if(c.page!=p) continue;
            auto &el=(p==0&&c.id==9)?*slider:ph.registerElement(p,c.id,c.type);
            printf("id %d type %d\n",c.id,c.type);
            bool ok;
            if(p==3&&c.id==7) ok=el.setValue(9.75f);
            else if(c.type==EL_TEXT||c.type==EL_BUTTON||c.type==EL_INPUT) ok=el.setValue(c.test);
            else ok=el.setValue(int32_t(atoi(c.test)));
            check(ok,"write");
            Sleep(120);
            check(el.setValue(c.original),"restore");
        }
    }
    check(ph.setPage(0),"return to 0");
    Sleep(300);
    int good=0;
    for(int i=0;i<100;i++)
        if(ph.getPage(&page)&&page==0&&ph.getVersion(&version)&&version==10) ++good;
    printf("Repeated reads %d/100 pairs\n",good);
    check(good==100,"repeated reads");
    printf("%d checks, %d failures\n",checks,failures);
    return failures?1:0;
}
