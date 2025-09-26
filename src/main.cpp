// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include <SPI.h>
#include "event_groups.h"
#include "mp3.h"

SPIClass my_spi(PE6, PE5, PE2);
EventGroupHandle_t eflags;
char paquet_tx[4][4] = {{0x02, 0x00, 0x08, 0x00}, {0x02, 0x02, 0x7A, 0x00}, {0x02, 0x03, 0x20, 0x00},{0x02, 0x0B, 0x2F, 0x2F}};

void my_interrupt(void)
{
    xEventGroupSetBitsFromISR(eflags, 0x01, NULL);
    
}

void my_pot(void*)
{
    uint8_t pot;
    analogReadResolution(12);

    while(true)
    {
        pot = analogRead(A0)*255/4096;
        paquet_tx[3][2] = pot;
        paquet_tx[3][3] = pot;

        digitalWrite(PE4, LOW);
        my_spi.transfer(paquet_tx[3], 4, SPI_TRANSMITONLY);
        digitalWrite(PE4, HIGH);
        
        vTaskDelay(250);
    }

}

void my_main(void *)
{
    uint16_t flag;
    for (int i=0; i<4; i++)
    {
        digitalWrite(PE4, LOW);
        my_spi.transfer(paquet_tx[i], 4, SPI_TRANSMITONLY);
        flag = xEventGroupWaitBits(eflags, 0x01, true, false, -1);
        digitalWrite(PE4, HIGH);
        vTaskDelay(8);
    }
    

    while (true)
    {
        for (int i = 0; i < 935; i++)
        {
            digitalWrite(PD12, LOW);
            my_spi.transfer((char*)(gandalf_sax_mp3_compressed+32*i), 32, SPI_TRANSMITONLY); 
            digitalWrite(PD12, HIGH);
            vTaskDelay(8);
        }
        for (int i = 0; i < 6; i++)
        {
            digitalWrite(PD12, LOW);
            my_spi.transfer((char*)(gandalf_sax_mp3_compressed+29921+i), 1, SPI_TRANSMITONLY);
            digitalWrite(PD12, HIGH);
            vTaskDelay(8);
        }


        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void setup()
{
    eflags = xEventGroupCreate();
    pinMode(PE4, OUTPUT);
    digitalWrite(PE4, HIGH);
    pinMode(PD12, OUTPUT);
    digitalWrite(PD12, HIGH);
    pinMode(PF8, INPUT);
    pinMode(A0, INPUT_ANALOG);
    SPISettings settings(100000, MSBFIRST, SPI_MODE0);
    my_spi.begin();
    my_spi.beginTransaction(settings);
    attachInterrupt(PF8, my_interrupt, RISING);

    xTaskCreate(my_pot, "my_pot", 1024, NULL, 1, NULL);          
    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
