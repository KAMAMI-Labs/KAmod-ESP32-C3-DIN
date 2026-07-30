//Ino Board: esp32 -> ESP32-WROOM_DA-Module
#include <HardwareSerial.h>

//LED
#define LED_PIN 8 

//RS485
#define RS485_RXD 20 //RO PIN
#define RS485_TXD 21 //DI PIN
#define RS485_RE_DE 10 //RE & DE PIN
#define RX_BUFF_SIZE 64
HardwareSerial RS485Port(0);

//----------------------------------
void rs485send(String to_send){
  RS485Port.flush();
  digitalWrite(RS485_RE_DE, HIGH);
  RS485Port.println(to_send);
  RS485Port.flush();
  digitalWrite(RS485_RE_DE, LOW);
}

//----------------------------------
void setup() {
  //Serial
  
  Serial.begin(115200);
  Serial.println("Hello. Configuring access point...");

  //RS485
  pinMode(RS485_RE_DE, OUTPUT);
  digitalWrite(RS485_RE_DE, LOW);
  RS485Port.setMode(UART_MODE_RS485_HALF_DUPLEX);
  RS485Port.begin(115200, SERIAL_8N1, RS485_RXD, RS485_TXD);
  //pinMode(RS485_RXD, INPUT);
  gpio_pullup_dis((gpio_num_t)20);

  //LED
  pinMode(LED_PIN, OUTPUT);
  for(int i=0; i<10; i++){
    digitalWrite(LED_PIN, LOW);
    delay(200);
    digitalWrite(LED_PIN, HIGH);
    delay(200);
  }
  Serial.println("Serial Hello");
  rs485send("RS485 Hello");
}

String ser_rec;
String rs_rec;
int tick;
//----------------------------------
void loop() {

  while (Serial.available()){
    char m;
    digitalWrite(LED_PIN, LOW);
    m = Serial.read();
    ser_rec += m;
    if (m == '\r'){
      delay(10);
      Serial.println("Sent via RS485");
      Serial.println(ser_rec);
      rs485send(ser_rec);
      ser_rec = "";
    }
    digitalWrite(LED_PIN, HIGH);
  }

  while (RS485Port.available()){
    char m;
    digitalWrite(LED_PIN, LOW);
    m = RS485Port.read();
    rs_rec += m;
    if (m == '\r'){
      delay(10);
      rs485send(rs_rec);
      Serial.println("Read via RS485");
      Serial.println(rs_rec);
      rs_rec = "";
    }
    digitalWrite(LED_PIN, HIGH);
  }

  delay(100);
  tick++;
  if (tick >= 50){
    digitalWrite(LED_PIN, LOW);
    tick = 0;
    Serial.println("Tick...");
    rs485send("Tick...");
    digitalWrite(LED_PIN, HIGH);
  }
}
