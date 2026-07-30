#include <Arduino.h>
#include <WiFi.h>
#include <WiFiAP.h>
#include "harddef.h"
#include "pro_leds.h"
#include "pro_io.h"
#include "pro_sett.h"
#include "pro_mess.h"
#include "pro_httpserver.h"
#include "pro_rsbus.h"
#include "pro_rtc.h"


void WiFiprepare(void);
void WiFiEvent(WiFiEvent_t event);

Harddef hd;
Leds leds(2);
IOs ios(4,1,2); //4 outputs, 1 input, 2 analog in
Sett sett;
ProMess mess;
ProHttpServer proserver(80);
RsBus rs485;
ProRTC i2crts;

void setup() {
  //------------------------------------------------------------
  //Serial.begin(115200);
  mess.begin(115200);
  rs485.begin(19200, RS485_RE_DE);

  leds.setup(YELLOW_LED, LED_PIN8, LED_ON);
  leds.setup(RED_LED, LED_PIN9, LED_ON);
  leds.begin();

  ios.setup_outputs(0, OUT1_PIN, 1);
  ios.setup_outputs(1, OUT2_PIN, 1);
  ios.setup_outputs(2, OUT3_PIN, 1);
  ios.setup_outputs(3, OUT4_PIN, 1);

  ios.setup_inputs(0, INPUT1_PIN, 0);

  ios.setup_analog(0, AIN1_PIN, A_RESH, A_RESL);
  ios.setup_analog(1, AIN2_PIN, A_RESH, A_RESL);

  ios.begin();
  ios.iread_click(0);

  mess.print(MESS_NL "SYSTEM STARTING...");

  for (int i=0; i<10; i++){
    leds.blink(YELLOW_LED, 50);
    //leds.blink(RED_LED, 50);
    delay(200);
  }

  mess.print(ios.iread(0));

  if (ios.iread_click(0)){
    for (int i=0; i<5; i++){
      //leds.blink(YELLOW_LED, 50);
      leds.blink(RED_LED, 50);
      delay(100);
    }
    if (!sett.begin(1)) while (1){};
  } else {
    if (!sett.begin(0)) while (1){};
  }

  //i2crts.begin();
  sett.temporary_wifi_access("MY_WIFI_SSID", "MY_WIFI_PASS");

  WiFiprepare();
  delay(100);

  proserver.io_funcs = &ios;
  //proserver.rtc_funcs = &i2crts;
  proserver.pro_sett(&sett);
  proserver.begin();
  //proserver.add_action("/wifisett", HTTP_ANY, ServerTools);
  proserver.start();
  mess.print(MESS_NL "WWW start");
}

//------------------------------------------------------------
void loop() {
    uint32_t i = 0;
    uint32_t rec_len = 0;
    uint32_t rec_del = 11;

    while (1){
      i++;
      if (i >= 100){
        //mess.print(MESS_NL "tick...");

        if (sett.apEN > 0){
          mess.print(MESS_NL MESS_NL "AP SSID: ", sett.ap_ssid);
          mess.print_ip4(MESS_NL "AP IP: ", WiFi.softAPIP());
           mess.print(MESS_NL "AP PASS: ", sett.ap_pass);
        } else {
          mess.print(MESS_NL "AP Disabled");
        }
        if (sett.staEN > 0) {
          mess.print(MESS_NL MESS_NL "WiFi SSID: ", sett.sta_ssid);
          mess.print_ip4(MESS_NL "WiFi IP: ", WiFi.localIP());
        } else {
          mess.print(MESS_NL "WiFi Disabled");
        }
        rs485.print(MESS_NL "RS485 test");

        //mess.print("\rTime=", (int32_t)i2crts.myRTC->getMinute());
        //mess.print(":");
        //mess.print((int32_t)i2crts.myRTC->getSecond());

        i = 0;
      }

      if (rec_len == rs485.rxbase()->fill_get()) {
        if (rec_del <= 10) rec_del++;
      } else {
        rec_del = 0;
      }
      if (rec_del == 10) {
        mess.print(MESS_NL "RS485 REC");
        rs485.print(MESS_NL "RS485 REC: ");
        rs485.print((ProBuff*)rs485.rxbase());
      }
      rec_len = rs485.rxbase()->fill_get();

      delay(100);
    }
}

//------------------------------------------------------------
void WiFiprepare(void){
  WiFi.onEvent(WiFiEvent);
  WiFi.mode(WIFI_AP_STA);

  //-----------
  if (sett.apEN > 0) {
    if(WiFi.softAPConfig(sett.apIP, sett.apGate, sett.apSub)) {
      if (WiFi.softAP(sett.ap_ssid, sett.ap_pass)){
        mess.print(MESS_NL "AP start, SSID: ", sett.ap_ssid);
        mess.print("; PASS: ", sett.ap_pass);
      } else {
        mess.print(MESS_NL "AP Fail...");
      }       
    } else {
      mess.print(MESS_NL "AP config Fail...");
    }
  } else {
    mess.print(MESS_NL "AP OFF");
  }
  
  //-----------
  bool status = true;
  if (sett.staEN > 0) {
    /*if (sett.staDHCP == 0){
      if(!WiFi.config(sett.staIP, sett.staGate, sett.staSub)) {
        mess.print(MESS_NL "WiFi net config Fail...");
        status = false;
      }
    }*/
    if (status){
      if (WiFi.begin(sett.sta_ssid, sett.sta_pass)){
        mess.print(MESS_NL "WiFi Conn, SSID: ", sett.sta_ssid);
        mess.print("; PASS: ", sett.sta_pass);
      } else {
        mess.print(MESS_NL "WiFi Fail...");
      }      
    } else {
      mess.print(MESS_NL "WiFi access config Fail...");
    }
  } else {
    mess.print(MESS_NL "WiFi Conn OFF");
  }
}


//------------------------------------------------------------
// Handler zdarzeń
void WiFiEvent(WiFiEvent_t event) {
  switch (event) {
    // --- STA (klient) ---
    case SYSTEM_EVENT_STA_CONNECTED:
      mess.print(MESS_NL "[STA] WiFi connected");
      leds.norm(YELLOW_LED, LED_ON);
      break;

    case SYSTEM_EVENT_STA_DISCONNECTED:
      mess.print(MESS_NL "[STA] WiFi disconnected");
      leds.norm(YELLOW_LED, LED_OFF);
      break;

    case SYSTEM_EVENT_STA_GOT_IP:
      mess.print_ip4(MESS_NL"[STA] WiFi IP: ", WiFi.localIP());
      sett.sip_new(sett.staDHCP_IP,  WiFi.localIP());
      leds.norm(YELLOW_LED, LED_ON);
      break;

    // --- AP (punkt dostepowy) ---
    case SYSTEM_EVENT_AP_START:
      mess.print(MESS_NL "[AP] Access Point Ready.");
      mess.print(MESS_NL "[AP] SSID: ", sett.ap_ssid);
      mess.print_ip4("[AP] AP IP: ", WiFi.softAPIP());
      break;

    case SYSTEM_EVENT_AP_STACONNECTED:
      mess.print(MESS_NL "[AP] AP new client.");
      //leds.norm(YELLOW_LED, LED_ON);
      leds.blink(RED_LED, 200);
      break;

    case SYSTEM_EVENT_AP_STADISCONNECTED:
      mess.print(MESS_NL "[AP] AP client disconnected.");
      //leds.norm(YELLOW_LED, LED_OFF);
      leds.blink(RED_LED, 200);
      break;

    default:
      break;
  }
}