// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include "event_groups.h"
#define BP PC13
#define LED PE11

EventGroupHandle_t myFlags;

void my_main(void *)
{
    int j = 0;

    // Setup the LCD display
    lcd_begin();

    while (true)
    {
        lcd_cls();

        lcd_locate(0, 10);
        lcd_printf("Mbed App Shield!");

        lcd_locate(0, 20);
        lcd_printf("Counting : %d", j++);

        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void main_bp(void *)
{
    typedef enum {appui, relache} etat_type;
    static etat_type etat = relache;

    while(true)
    {
        switch (etat)
        {
        case relache:
            if (digitalRead(BP) == 1)
            {
                etat = appui;
            }
            break;
        
        case appui:
            if (digitalRead(BP) == 0)
            {
                etat = relache;
                xEventGroupSetBits(myFlags, 0x04);
            }
            break;
        default:
            break;
        }

        vTaskDelay(100/portTICK_PERIOD_MS);
    }
}

void main_led(void *)
{
    uint32_t flags;
    while(true)
    {
        flags = xEventGroupWaitBits(myFlags, 0x04, pdTRUE, pdFALSE, -1);
        if ((flags & 0x04) == 0x04)
        {
            digitalToggle(LED);
        }
    }

}



void setup()
{
    myFlags = xEventGroupCreate();
    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    xTaskCreate(main_bp, "main_bp", 1024, NULL, 1, NULL);
    xTaskCreate(main_led, "main_led", 1024, NULL, 1, NULL);
    pinMode(BP, INPUT_PULLDOWN);
    pinMode(LED, OUTPUT);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
