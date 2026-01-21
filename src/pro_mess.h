#ifndef _PROMESS_H_
#define _PROMESS_H_

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include <Arduino.h>
#include "inttypes.h"
#include "pro_buff.h"

#define MESS_TASK_PRIO        1
#define MESS_TASK_STACK       (2*1024)
#define MESS_TASK_DELAY       100
#define MESS_TASK_MAX_SEND    16
#define MESS_BUFF_LEN         (uint32_t)(4*1024)  

#define MESS_ALL_MASK         (uint32_t)0xFFFFFFFF
#define MESS_FLAG_READY       (uint32_t)(1<<0)
#define MESS_FLAG_PAGE        (uint32_t)(1<<1)
#define MESS_NL                "\r\n"


class ProMess{
    private:
        //static HardwareSerial* ser_;
        static HWCDC* ser_;
        static ProBuff* buff_;
        static uint32_t ena_mask_;
        static uint32_t mess_mask_;
        static TaskHandle_t messTaskHandle_;
        static SemaphoreHandle_t messMutex;
        static void messTask(void* obj);

    public:
        ProMess();
        ~ProMess();
        static void begin(uint32_t baud);
        static void begin();
        static ProBuff* txbase();

        static void ena_mask(uint32_t flags);

        static void print(const char* mess);
        static void print(char* mess);
        static void print(String* smess);
        static void print(uint32_t val);
        static void nl();
        static void nl(uint32_t mess_mask);

        static void print(const char* mess, char* txt);
        static void print(const char* mess, uint8_t* txt);
        static void print(const char* mess, String stxt);
        static void print(const char* mess, uint32_t val);

        static void print_ip4(const char* mess, uint8_t* ip);
        static void print_ip4(const char* mess, IPAddress ip);
};



#endif