// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include <Wire.h>
#include "HardwareSerial.h"

int8_t XOUT;
int8_t YOUT;
int8_t ZOUT;

float x;
float y;
float z;


// void serialEvent()
// {

//     Serial.println(y*90);

// }

// void main_producteur(void *)
// {
//     Serial.begin(115200, SERIAL_8N1);

//     while (true)
//     {
//         serialEventRun();

//         vTaskDelay(50);
//     }
// }




void my_main(void *)
{
    lcd_begin();
    char paquet_rx[3];

    char paquet_tx1[2] = {0x07, 0x00};
    char paquet_tx2[2] = {0x08, 0x21};
    char paquet_tx3[2] = {0x07, 0x01};

    Wire.beginTransmission(0x4C);
    Wire.write(paquet_tx1, 2);
    Wire.endTransmission(true);
    Wire.beginTransmission(0x4C);
    Wire.write(paquet_tx2, 2);
    Wire.endTransmission(true);
    Wire.beginTransmission(0x4C);
    Wire.write(paquet_tx3, 2);
    Wire.endTransmission(true);
    while (true)
    {
        Wire.beginTransmission(0x4C);
        Wire.write(0x00);
        Wire.endTransmission(false);
        Wire.requestFrom(0x4C, 3);

        paquet_rx[0] = Wire.read();
        paquet_rx[1] = Wire.read();
        paquet_rx[2] = Wire.read();

        XOUT = paquet_rx[0];
        YOUT = paquet_rx[1];
        ZOUT = paquet_rx[2];

        XOUT = XOUT << 2;
        XOUT = XOUT >> 2;
        YOUT = YOUT << 2;
        YOUT = YOUT >> 2;
        ZOUT = ZOUT << 2;
        ZOUT = ZOUT >> 2;

        x = (float)XOUT * (1.5/32);
        y = (float)YOUT * (1.5/32);
        z = (float)ZOUT * (1.5/32);

        lcd_cls();
        lcd_locate(0,10);
        lcd_printf("XOUT:%.2f", x);
        lcd_locate(0,20);
        lcd_printf("YOUT:%.2f", y);
        lcd_locate(0,30);
        lcd_printf("ZOUT:%.2f", z);

        Serial.println(y*90);

        
        vTaskDelay(1000 );
    }
}

void setup()
{
    Wire.begin();
    Wire.setClock(100000);

    Serial.begin(115200);

    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    // xTaskCreate(main_producteur, "main_producteur", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
