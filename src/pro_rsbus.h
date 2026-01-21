#ifndef _PRORSBUS_H_
#define _PRORSBUS_H_

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include <Arduino.h>
#include "inttypes.h"
#include "pro_buff.h"

#define RSBUS_TASK_PRIO        2
#define RSBUS_TASK_STACK       (2*1024)
#define RSBUS_TASK_DELAY       10
#define RSBUS_TASK_MAX_SEND    128
#define RSBUS_BUFF_LEN         (uint32_t)(1*256)  
#define RSBUS_RBUFF_LEN         (uint32_t)(1*256)  


class RsBus{
    private:
        static HardwareSerial* ser_;
        static ProBuff* buff_;
        static ProBuff* rbuff_;
        static TaskHandle_t rsbusTaskHandle_;
        static SemaphoreHandle_t rsbusMutex;
        static void rsbusTask(void* obj);
        static uint32_t tx_en_pin_;

    public:
        RsBus();
        ~RsBus();
        static void begin(uint32_t baud, uint32_t txen_pin);
        static void begin();
        static ProBuff* rxbase();
        static ProBuff* txbase();

        static void print(const char* mess);
        static void print(char* mess);
        static void print(String* smess);
        static void print(uint32_t val);

        static void print(const char* mess, char* txt);
        static void print(const char* mess, uint8_t* txt);
        static void print(const char* mess, String stxt);
        static void print(const char* mess, uint32_t val);

        static void rxtrans(ProBuff* destbuff);
};



#endif