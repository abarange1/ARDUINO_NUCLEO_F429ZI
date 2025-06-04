// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"

int count = 0;

void my_main(void *)
{
    int j = 0;

    // Setup the LCD display
    lcd_begin();

    while (true)
    {
        lcd_cls();
        lcd_locate(0, 10);
        lcd_printf("Count: %d", count);
        vTaskDelay(50 / portTICK_PERIOD_MS);
    }   
}

void my_CCA()
{
    if (!digitalRead(PC9)^digitalRead(PC8))
    {
        count--;
    }
    else
    {
        count++;
    }
}


void setup()
{
    pinMode(PC8, INPUT_PULLDOWN);
    pinMode(PC9, INPUT_PULLDOWN);

    attachInterrupt(PC8, my_CCA, CHANGE);


    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
