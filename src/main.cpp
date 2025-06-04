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

uint32_t flags;
EventGroupHandle_t myFlags;


typedef enum {appui, relache} etat_type;


void main_up(void *)
{
    flags = xEventGroupWaitBits(myFlags, 0x0..., pdTRUE, pdFALSE, -1);
    if ((flags & 0x0...))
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

void main_left(void *)
{
    static etat_type etat = relache;
    while(true)
    {
        switch (etat)
        {
        case relache:
            if (digitalRead(LEFT) == 1)
            {
                xEventGroupSetBits(myFlags, 0x04);
                etat = appui;
            }
            break;
        case appui:
            if (digitalRead(LEFT) == 0)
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

void main_right(void *)
{
    static etat_type etat = relache;
    while(true)
    {
        switch (etat)
        {
        case relache:
            if (digitalRead(RIGHT) == 1)
            {
                xEventGroupSetBits(myFlags, 0x08);
                etat = appui;
            }
            break;
        case appui:
            if (digitalRead(RIGHT) == 0)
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

void my_main(void *)
{
    // Setup the LCD display
    lcd_begin();

}

void setup()
{
    myFlags = xEventGroupCreate();
    
    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    xTaskCreate(main_up, "main_up", 1024, NULL, 1, NULL);
    xTaskCreate(main_down, "main_down", 1024, NULL, 1, NULL);
    xTaskCreate(main_left, "main_left", 1024, NULL, 1, NULL);
    xTaskCreate(main_right, "main_right", 1024, NULL, 1, NULL);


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