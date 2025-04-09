// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include "JOG.h"
#include "IHM.h"
#include <iostream>
#include <string>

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
        std::string message = "";
        value = jog.getJog();
        
        if (value & 0x01)//up
        {
            valueB = valueB & 0x36E;
            message += " UP";
        }
        if (value & 0x02)//down
        {
            valueB = ~valueB;
            message += " DOWN";
        }
        if (value & 0x04)//right
        {
            valueB = valueB >> 1;
            message += " RIGHT";
        }
        if (value & 0x08)//left
        {
            valueB = valueB << 1;
            message += " LEFT";
        }
        if (value & 0x10)//center
        {
            valueB = valueB | 0x3FF;
            message += " CENTER";
        }
        ihm.bargraph(valueB);

        lcd_cls();

        lcd_locate(0, 10);
        lcd_printf("D: %s", message.c_str());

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
