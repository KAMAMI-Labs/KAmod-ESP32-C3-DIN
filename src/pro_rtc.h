#ifndef _PRORTC_H_
#define _PRORTC_H_

#include "inttypes.h"
#include <DS3231.h>
#include <Wire.h>

class ProRTC{
    private:

    
    public:
        DS3231* myRTC; 
        ProRTC();
        ~ProRTC();
        bool begin();

};

#endif