#include <Arduino.h>
#include "pro_rtc.h"

#define SDA_PIN     3
#define SCL_PIn     2
#define I2C_FREQ    100000




ProRTC::ProRTC(){}
ProRTC::~ProRTC(){}

//-----------------------------------------------------------------------------------
bool ProRTC::begin(){
    ProRTC::myRTC = new DS3231;

    Wire.begin(SDA_PIN, SCL_PIn, I2C_FREQ);

    return true;
}