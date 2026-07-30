
#include "pro_txt_tools.h"
#include "pro_rsbus.h"

HardwareSerial* RsBus::ser_ = NULL;
ProBuff* RsBus::buff_ = NULL;
ProBuff* RsBus::rbuff_ = NULL;
TaskHandle_t RsBus::rsbusTaskHandle_ = NULL;
SemaphoreHandle_t RsBus::rsbusMutex = NULL;
uint32_t RsBus::tx_en_pin_ = 10;

RsBus::RsBus(){
}

RsBus::~RsBus(){
    delete[] RsBus::buff_;
}

void RsBus::begin(uint32_t baud, uint32_t txen_pin){
    RsBus::buff_ = new ProBuff(RSBUS_BUFF_LEN);
    RsBus::buff_->clear();
    RsBus::rbuff_ = new ProBuff(RSBUS_RBUFF_LEN);
    RsBus::rbuff_->clear();
    
    RsBus::ser_ = &Serial;
    RsBus::tx_en_pin_ = txen_pin;
    pinMode(RsBus::tx_en_pin_, OUTPUT);
    digitalWrite(RsBus::tx_en_pin_, 0);
    //pinMode(20, INPUT);
    ser_->setMode(UART_MODE_RS485_HALF_DUPLEX);
    ser_->begin(baud, SERIAL_8N1, 20, 21);
    gpio_pullup_dis(GPIO_NUM_20);

    rsbusMutex = xSemaphoreCreateRecursiveMutex(); 
    xTaskCreate(rsbusTask, "RSbusTask", RSBUS_TASK_STACK, (void*)NULL, RSBUS_TASK_PRIO, &RsBus::rsbusTaskHandle_);
}

void RsBus::begin(){
    begin(115200, 10);
}

ProBuff* RsBus::rxbase(){
    return RsBus::rbuff_;
}

ProBuff* RsBus::txbase(){
    return RsBus::buff_;
}

void RsBus::rsbusTask(void* obj){
    uint32_t i = 0;
    uint32_t rec_delay = 0;
    int32_t c;

    
    while(1){
        if (RsBus::ser_->available()){
            i = 0;
            while (1) {
                c = RsBus::ser_->read();
                if (c > -1) 
                    RsBus::rbuff_->add((uint8_t)c);
                else
                    break;
                i++;
                if (i > RSBUS_TASK_MAX_SEND) break;                    
            }
        }

        if (RsBus::buff_->data_check()){
            RsBus::ser_->flush();
            digitalWrite(RsBus::tx_en_pin_, 1);
            
            i = 0;
            while (RsBus::buff_->data_check()){    
                RsBus::ser_->write(RsBus::buff_->data_get());
                i++;
                if (i > RSBUS_TASK_MAX_SEND) break;
            }
            RsBus::ser_->flush(true);
            digitalWrite(RsBus::tx_en_pin_, 0);
            //Clear buffer
            //while (RsBus::ser_->available()){
            //    RsBus::ser_->read();
            //}
        }

        if (RsBus::buff_->data_check()){
            vTaskDelay(0);
        } else {
            vTaskDelay(RSBUS_TASK_DELAY / portTICK_PERIOD_MS);
        }
    }
}

//-----------------------------------------------------------------------------------
void RsBus::print(const char* mess){
    if (xSemaphoreTakeRecursive(rsbusMutex, portMAX_DELAY)){
        RsBus::buff_->text_add(mess);
        xSemaphoreGiveRecursive(rsbusMutex);
    }
}

void RsBus::print(char* mess){
    RsBus::print((const char*)mess);
}

//-----------------------------------------------------------------------------------
void RsBus::print(ProBuff* srcBuff){
    if (xSemaphoreTakeRecursive(rsbusMutex, portMAX_DELAY)){
        while (srcBuff->data_check()){
            RsBus::buff_->text_add((char)srcBuff->data_get());
        }
        xSemaphoreGiveRecursive(rsbusMutex);
    }
}

void RsBus::print(String* smess){
    if (xSemaphoreTakeRecursive(rsbusMutex, portMAX_DELAY)){
        uint32_t len = smess->length();
        uint32_t i = 0;
        while(i<len){
            buff_->text_add(smess->charAt(i)); i++;
        }
        xSemaphoreGiveRecursive(rsbusMutex);
    }
}

void RsBus::print(uint32_t val){
    if (xSemaphoreTakeRecursive(rsbusMutex, portMAX_DELAY)){
        buff_->text_add(val);
        xSemaphoreGiveRecursive(rsbusMutex);
    }
}

//-----------------------------------------------------------------------------------
void RsBus::print(const char* mess, char* txt){
    if (xSemaphoreTakeRecursive(rsbusMutex, portMAX_DELAY)){
        print(mess); print(txt);
        xSemaphoreGiveRecursive(rsbusMutex);
    }
}

void RsBus::print(const char* mess, uint8_t* txt){
    if (xSemaphoreTakeRecursive(rsbusMutex, portMAX_DELAY)){
        print(mess); print((char*)txt);
        xSemaphoreGiveRecursive(rsbusMutex);
    }
}

void RsBus::print(const char* mess, String stxt){
    if (xSemaphoreTakeRecursive(rsbusMutex, portMAX_DELAY)){
        print(mess); print(&stxt);
        xSemaphoreGiveRecursive(rsbusMutex);
    }
}

void RsBus::print(const char* mess, uint32_t val){
    if (xSemaphoreTakeRecursive(rsbusMutex, portMAX_DELAY)){
        print(mess); print(val);
        xSemaphoreGiveRecursive(rsbusMutex);
    }
}

//-----------------------------------------------------------------------------------


