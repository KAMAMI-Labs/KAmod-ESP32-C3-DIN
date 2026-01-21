#ifndef _HARDDEF_H_
#define _HARDDEF_H_

#include "inttypes.h"


//RS485
#define RS485_RXD       20 //RO PIN
#define RS485_TXD       21 //DI PIN
#define RS485_RE_DE     10 //RE & DE PIN

//I2C
#define I2C_SDA         3
#define I2C_SCL         2

//OUTPUTS
#define OUT1_PIN        7
#define OUT2_PIN        6
#define OUT3_PIN        5
#define OUT4_PIN        4
#define OUT_ON           1
#define OUT_OFF          0
//#define OUTPUT_ON       1
//#define OUTPUT_OFF      0

//INPUTS
#define AIN1_PIN         1
#define AIN2_PIN         0
#define A_RESH           1000
#define A_RESL           90

#define INPUT1_PIN      8
#define IN_ON           0
#define IN_OFF         1
//#define OUTPUT_ON       1
//#define OUTPUT_OFF      0

//LEDs
#define LED_PIN8        8
#define LED_PIN9        9
#define YELLOW_LED      0
#define RED_LED         1

#define LED_ON          0
#define LED_OFF         1

class Harddef{

};

#endif