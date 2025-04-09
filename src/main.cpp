// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include "JOG.h"
#include "IHM.h"
#include <iostream>

void my_main(void *)
{
    int j = 0;
    IHM ihm;
    JOG jog;
    uint8_t value;
    uint16_t valueB;
    

    // Setup the LCD display
    lcd_begin();

    while (true)
    {
        value = jog.getJog();
        valueB = 0x000;

        if (value & 0x01)
        {
            valueB = valueB | 0x100;
        }
        if (value & 0x02)
        {
            valueB = valueB | 0x40;
        }
        if (value & 0x04)
        {
            valueB = valueB | 0x04;
        }
        if (value & 0x08)
        {
            valueB = valueB | 0x10;
        }
        if (value & 0x10)
        {
            valueB = valueB | 0x01;
        }
        ihm.bargraph(valueB);

        


        lcd_cls();

        lcd_locate(0, 10);
        lcd_printf("Valeur LED : %d %x", value, value);

        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}

void setup()
{
    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
