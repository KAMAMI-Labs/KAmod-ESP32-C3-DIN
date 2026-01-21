
#include "pro_txt_tools.h"
#include "pro_mess.h"

HWCDC* ProMess::ser_ = NULL;
//HardwareSerial* ProMess::ser_ = NULL;
ProBuff* ProMess::buff_ = NULL;
uint32_t ProMess::ena_mask_ = 0;
uint32_t ProMess::mess_mask_ = 0;
TaskHandle_t ProMess::messTaskHandle_ = NULL;
SemaphoreHandle_t ProMess::messMutex = NULL;

ProMess::ProMess(){
    //ProMess::messbuff_ = new ProBuff(MESS_BUFF_LEN);
}

ProMess::~ProMess(){
    delete[] ProMess::buff_;
}

void ProMess::begin(uint32_t baud){
    ProMess::buff_ = new ProBuff(MESS_BUFF_LEN);
    ProMess::buff_->clear();
    ProMess::ena_mask_ = MESS_ALL_MASK;
    ProMess::mess_mask_ = MESS_ALL_MASK;
    //ProMess::ser_ = &Serial;
    ProMess::ser_ = &USBSerial;
    ser_->begin(baud);
    messMutex = xSemaphoreCreateRecursiveMutex(); 
    xTaskCreate(messTask, "MessTask", MESS_TASK_STACK, (void*)NULL, MESS_TASK_PRIO, &ProMess::messTaskHandle_);
    /*uint32_t val;
    uint8_t val8;

    TxtTools::txt2val((uint8_t*)"1233", &val);
    ProMess::print(MESS_NL "val: ", val);
    
    TxtTools::txt2val((uint8_t*)"4566", &val8);
    ProMess::print(MESS_NL "val8: ", val8);

    TxtTools::txt2val((String)"4566", &val);
    ProMess::print(MESS_NL "val: ", val);
    
    TxtTools::txt2val((String)"55", &val8);
    ProMess::print(MESS_NL "val8: ", val8);

    ProMess::nl();
    TxtTools::bytes2valtxt(ProMess::buff_, (uint8_t*)"\x88\x44\x22\x11", 4, '.');
    */
}

void ProMess::begin(){
    begin(115200);
}

ProBuff* ProMess::txbase(){
    return ProMess::buff_;
}

void ProMess::ena_mask(uint32_t ena_mask){
    ProMess::ena_mask_ = ena_mask;
    ProMess::ena_mask_ |= MESS_FLAG_READY;
}

void ProMess::messTask(void* obj){
    uint32_t i = 0;
    while(1){
        i = 0;
        while (ProMess::buff_->data_check()){
            ProMess::ser_->write(ProMess::buff_->data_get());
            i++;
            if (i > MESS_TASK_MAX_SEND) break;
        }
        if (ProMess::buff_->data_check()){
            vTaskDelay(0);
        } else {
            vTaskDelay(MESS_TASK_DELAY / portTICK_PERIOD_MS);
        }
    }
}

//-----------------------------------------------------------------------------------
void ProMess::print(const char* mess){
    if (xSemaphoreTakeRecursive(messMutex, portMAX_DELAY)){
        if ((ProMess::ena_mask_ & (ProMess::mess_mask_ | MESS_FLAG_READY)) > 0){
            ProMess::buff_->text_add(mess);
        }
        xSemaphoreGiveRecursive(messMutex);
    }
}

void ProMess::print(char* mess){
    ProMess::print((const char*)mess);
}

void ProMess::print(String* smess){
    if (xSemaphoreTakeRecursive(messMutex, portMAX_DELAY)){
        uint32_t len = smess->length();
        uint32_t i = 0;
        while(i<len){
            buff_->text_add(smess->charAt(i)); i++;
        }
        xSemaphoreGiveRecursive(messMutex);
    }
}

void ProMess::print(uint32_t val){
    if (xSemaphoreTakeRecursive(messMutex, portMAX_DELAY)){
        if ((ProMess::ena_mask_ & (ProMess::mess_mask_ | MESS_FLAG_READY)) > 0){
           buff_->text_add(val);
        }
        xSemaphoreGiveRecursive(messMutex);
    }
}

void ProMess::nl(){
    print(MESS_NL);
}

void ProMess::nl(uint32_t mess_mask){
    ProMess::mess_mask_ = mess_mask;
    nl();
}

//-----------------------------------------------------------------------------------
void ProMess::print(const char* mess, char* txt){
    if (xSemaphoreTakeRecursive(messMutex, portMAX_DELAY)){
        print(mess); print(txt);
        xSemaphoreGiveRecursive(messMutex);
    }
}

void ProMess::print(const char* mess, uint8_t* txt){
    if (xSemaphoreTakeRecursive(messMutex, portMAX_DELAY)){
        print(mess); print((char*)txt);
        xSemaphoreGiveRecursive(messMutex);
    }
}

void ProMess::print(const char* mess, String stxt){
    if (xSemaphoreTakeRecursive(messMutex, portMAX_DELAY)){
        print(mess); print(&stxt);
        xSemaphoreGiveRecursive(messMutex);
    }
}

void ProMess::print(const char* mess, uint32_t val){
    if (xSemaphoreTakeRecursive(messMutex, portMAX_DELAY)){
        print(mess); print(val);
        xSemaphoreGiveRecursive(messMutex);
    }
}

void ProMess::print_ip4(const char* mess, uint8_t* ip){
    if (xSemaphoreTakeRecursive(messMutex, portMAX_DELAY)){
        if ((ProMess::ena_mask_ & (ProMess::mess_mask_ | MESS_FLAG_READY)) > 0){
            print(mess);
            TxtTools::bytes2valtxt(buff_, ip, 4, '.');
        }
        xSemaphoreGiveRecursive(messMutex);
    }        
}

void ProMess::print_ip4(const char* mess, IPAddress ip){
    if (xSemaphoreTakeRecursive(messMutex, portMAX_DELAY)){
        uint32_t nip = ip;
        print_ip4(mess, (uint8_t*)&nip);
        xSemaphoreGiveRecursive(messMutex);
    }        
}
//-----------------------------------------------------------------------------------


