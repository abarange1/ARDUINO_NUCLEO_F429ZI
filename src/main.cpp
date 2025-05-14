// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include "event_groups.h"
#define LED PE11
#define UP PC3
#define DOWN PD11
#define RIGHT PF10
#define LEFT PF5
#define CENTER PF14

EventGroupHandle_t myFlags;


typedef enum {appui, relache} etat_type;


void main_up(void *)
{
    static etat_type etat = relache;
    while(true)
    {
        switch (etat)
        {
        case relache:
            if (digitalRead(UP) == 1)
            {
                xEventGroupSetBits(myFlags, 0x01);
                etat = appui;
            }
            break;
        case appui:
            if (digitalRead(UP) == 0)
            {
                etat = relache;
            }
            break;
        default:
            break;
        }
    }
    vTaskDelay(100/portTICK_PERIOD_MS);
}

void main_down(void *)
{
    static etat_type etat = relache;
    while(true)
    {
        switch (etat)
        {
        case relache:
            if (digitalRead(DOWN) == 1)
            {
                xEventGroupSetBits(myFlags, 0x02);
                etat = appui;
            }
            break;
        case appui:
            if (digitalRead(DOWN) == 0)
            {
                etat = relache;
            }
            break;
        default:
            break;
        }
    }
    vTaskDelay(100/portTICK_PERIOD_MS);
}

void main_led(void *)
{
    uint32_t flags;
    while(true)
    {
        flags = xEventGroupWaitBits(myFlags, 0x03, pdTRUE, pdFALSE, -1);
        if ((flags & 0x01) == 0x01)
        {
            digitalWrite(LED, 0);
        }
        if ((flags & 0x02) == 0x02)
        {
            digitalWrite(LED, 1);
        }
    }
}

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

void setup()
{
    myFlags = xEventGroupCreate();
    
    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    xTaskCreate(main_up, "main_up", 1024, NULL, 1, NULL);
    xTaskCreate(main_down, "main_down", 1024, NULL, 1, NULL);
    xTaskCreate(main_led, "main_led", 1024, NULL, 1, NULL);

    pinMode (UP, INPUT_PULLDOWN);
    pinMode (DOWN, INPUT_PULLDOWN);
    pinMode (LEFT, INPUT_PULLDOWN);
    pinMode (RIGHT, INPUT_PULLDOWN);
    pinMode (CENTER, INPUT_PULLDOWN);
    pinMode (LED, OUTPUT);

    // Start the scheduler
    vTaskStartScheduler();

}

void loop()
{
    // Empty. Things are done in my_main
}
