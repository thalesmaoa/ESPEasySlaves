#include <Arduino.h>

// This file is to be loaded onto an STM32F103C8 as a simple IO extender to the ESP module.
// Communication between ESP and STM32 is using the I2C bus, so only two wires needed.
// BluePill 
// - I2C1: SDA – PB7 or PB9 | SCL – PB6 or PB8
// - I2C2: SDA – PB11 | SCL – PB10. 
// Configure it before upload it. 
// ESP I2C can be configured but they are on GPIO-4 and GPIO-5 by default.

#include <Wire.h>

#define I2C_ADDRESS        0x7f
#define I2C_INTERFACE      1

#if I2C_INTERFACE == 1
  #define I2C_SCL_PIN       PB6 // PB8  
  #define I2C_SDA_PIN       PB7 // PB9
#else
  #define I2C_SCL_PIN       PB10
  #define I2C_SDA_PIN       PB11
#endif


#define I2C_MSG_IN_SIZE    4
#define I2C_MSG_OUT_SIZE   4

#define CMD_DIGITAL_WRITE  1
#define CMD_DIGITAL_READ   2
#define CMD_ANALOG_WRITE   3
#define CMD_ANALOG_READ    4
// #define CMD_CONFIG_PIN     5
// #define CFG_PIN_DIGITALIN  1
// #define CFG_PIN_DIGITALOUT 2
// #define CFG_PIN_ANALOGIN   3 

// Tabela de mapeamento: Índice (Byte recebido) -> Pino Físico STM32
// Você pode alterar a ordem ou os pinos conforme sua necessidade física.
const uint32_t pinMap[] = {
  // --- GROUP 1: PURE DIGITAL (GPIO) ---
  // digitalRead() and digitalWrite() only.
  // Most are 5V tolerant (FT).
  PA8,  // ID 0
  PA9,  // ID 1  (Default TX1)
  PA10, // ID 2  (Default RX1)
  PB5,  // ID 3
  // PB6,  // ID 4  (I2C1 SCL / TIM4_CH1)
  // PB7,  // ID 5  (I2C1 SDA / TIM4_CH2)
  PB8,  // ID 6  (I2C1 SCL / TIM4_CH3 / CAN RX)
  PB9,  // ID 7  (I2C1 SDA / TIM4_CH4 / CAN TX)
  PB10, // ID 8  (I2C2 SCL / UART3 TX)
  PB11, // ID 9  (I2C2 SDA / UART3 RX)
  PB12, // ID 10  (SPI2 NSS)
  PB13, // ID 11  (SPI2 SCK)
  PB14, // ID 12  (SPI2 MISO)
  PB15, // ID 13  (SPI2 MOSI)

  // --- GROUP 2: SPECIAL PINS (Use with caution) ---
  PA15, // ID 14  (JTAG - OK if JTAG is disabled/remapped)
  PB3,  // ID 15  (JTAG - OK if JTAG is disabled/remapped)
  PB4,  // ID 16  (JTAG - OK if JTAG is disabled/remapped)
  PC13, // ID 17  (Onboard LED - Inverted Logic)
  // PC14, // ID 18  (32k Oscillator - Use with caution)
  // PC15,  // ID 19  (32k Oscillator - Use with caution)
  
  // --- GROUP 3: ANALOG INPUTS (ADC1) ---
  // These pins accept analogRead() as well as digitalRead()/digitalWrite()
  PA0,  // ID 20
  PA1,  // ID 21
  PA2,  // ID 22
  PA3,  // ID 23
  PA4,  // ID 24
  PA5,  // ID 25
  PA6,  // ID 26
  PA7,  // ID 27
  PB0,  // ID 28
  PB1,  // ID 29
};

volatile uint8_t sendBuffer[I2C_MSG_OUT_SIZE];

void receiveEvent(int);
void clearSendBuffer();
void requestEvent();

// Semihosting
// extern "C" void initialise_monitor_handles(void);

void setup()
{
  // Semihosting
  // initialise_monitor_handles();   /* This Function MUST come before the first printf() */
  for (int i = 0; i < 30; i++){
    if (i >=20)
      pinMode(pinMap[i], INPUT_ANALOG);
    else
      pinMode(pinMap[i], INPUT_PULLUP);
  }

  Wire.setSCL(I2C_SCL_PIN);
  Wire.setSDA(I2C_SDA_PIN);
  Wire.begin(I2C_ADDRESS);
  Wire.onReceive(receiveEvent);
  Wire.onRequest(requestEvent);
}

void loop() {}

void receiveEvent(int count)
{
  if (count == I2C_MSG_IN_SIZE)
  {
    byte cmd = Wire.read();
    byte portIndex = Wire.read();
    int value = Wire.read();
    value += Wire.read()*256; 

    if (portIndex >= 29) return;
    uint32_t port = pinMap[portIndex];

    switch(cmd)
      {

        case CMD_DIGITAL_WRITE:
          pinMode(port, OUTPUT);
          digitalWrite(port,value);
          break;

        case CMD_DIGITAL_READ:
          pinMode(port, INPUT_PULLUP);
          clearSendBuffer();
          sendBuffer[0] = digitalRead(port);
          break;

        case CMD_ANALOG_WRITE:
          pinMode(port, OUTPUT);
          analogWrite(port,value);
          break;

        case CMD_ANALOG_READ:
          if (portIndex < 20) return;
          clearSendBuffer();
          int valueRead = analogRead(port);
          sendBuffer[0] = valueRead & 0xff;
          sendBuffer[1] = valueRead >> 8;
          break;
      }
  }
}

void clearSendBuffer()
{
  for(byte x=0; x < sizeof(sendBuffer); x++)
    sendBuffer[x]=0;
}

void requestEvent()
{
  Wire.write((const uint8_t*)sendBuffer,sizeof(sendBuffer));
}
