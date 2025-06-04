// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include "event_groups.h"

uint32_t start;
EventGroupHandle_t eflags;

void my_isr_rise_fall()
{
    uint32_t duree;

    if (digitalRead(PF14))
    {
        start = millis();
    }
    else
    {
        duree = millis() - start;

        if (duree > 500){
            xEventGroupSetBitsFromISR(eflags, 0x02, NULL);
        }
        else if (duree > 100){
            xEventGroupSetBitsFromISR(eflags, 0x01, NULL);
        }
        else{

        }
    }
}

void main_consommateur(void *)
{
    uint32_t flag_read;
    
    while(1)
    {
        flag_read = xEventGroupWaitBits(eflags, 0x03, true, false, -1);

        if ((flag_read & 0x01) == 0x01)
        {
            digitalWrite(PE11, 0);
            vTaskDelay(250);
            digitalWrite(PE11, 1);
            vTaskDelay(1000);
        }

        if ((flag_read & 0x02) == 0x02)
        {
            digitalWrite(PE11, 0);
            vTaskDelay(1500);
            digitalWrite(PE11, 1);
            vTaskDelay(1000);
        }
    }
}

void main_producteur(void *)
{
    attachInterrupt(PF14, &my_isr_rise_fall, CHANGE);

    while(true){
        vTaskDelay(1000);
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

        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}


void setup()
{
    pinMode(PF14, INPUT_PULLDOWN);
    pinMode(PE11, OUTPUT);
    
    eflags = xEventGroupCreate();

    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    xTaskCreate(main_producteur, "main_producteur", 1024, NULL, 1, NULL);
    xTaskCreate(main_consommateur, "main_consommateur", 1024, NULL, 1, NULL);
    

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
