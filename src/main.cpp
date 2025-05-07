// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"

#define Rouge PB14
#define Verte PB0
#define Bleu PB7

void my_main(void *)
{
    int j = 0;

    // Setup the LCD display
    lcd_begin();

    while (true)
    {
        lcd_cls();


    }
}


void my_task1(void *)
{
    while(true)
    {
        digitalToggle(Verte);
        vTaskDelay(250);
        digitalToggle(Verte);
        vTaskDelay(250);
    }
}

void my_task2(void *)
{
    while(true)
    {
        digitalToggle(Bleu);
        vTaskDelay(500);
        digitalToggle(Bleu);
        vTaskDelay(500);
    }
}

void my_task3(void *)
{
    while(true)
    {
        digitalToggle(Rouge);
        vTaskDelay(1000);
        digitalToggle(Rouge);
        vTaskDelay(1000);
    }
}


void setup()
{

    pinMode(Rouge, OUTPUT);
    pinMode(Verte, OUTPUT);
    pinMode(Bleu, OUTPUT);
    digitalWrite(Rouge, 1);
    digitalWrite(Verte, 1);
    digitalWrite(Bleu, 1);



    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    xTaskCreate(my_task1, "my_task1", 1024, NULL, 1, NULL);
    xTaskCreate(my_task2, "my_task2", 1024, NULL, 1, NULL);
    xTaskCreate(my_task3, "my_task3", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
