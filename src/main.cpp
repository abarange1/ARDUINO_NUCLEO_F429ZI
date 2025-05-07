// Copyright (c) 2024 Antoine TRAN TAN
#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#define bp PC13

uint8_t j = 0;

typedef enum{appui, relache} etat_type;
void automate(void *)
{
    static etat_type etat = relache;
    while(true)
    {
        switch (etat)
        {
        case relache:
            if(digitalRead(bp) == 1)
            {
                j++;
                
                etat = appui;
            }
            break;
        case appui:
            if(digitalRead(bp) == 0)
            {
                j = j;
                etat = relache;
                
            }
            break;
        }
        vTaskDelay(100);

    }
    
    
    
}

void my_main(void *)
{
    

    lcd_begin();
    while (true)
    {
        lcd_cls();
        lcd_locate(0, 10);
        lcd_printf("Val cpt: %d", j);
        vTaskDelay(200);

    }
}
void setup()
{
    pinMode(bp, INPUT_PULLDOWN);
    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    xTaskCreate(automate, "automate", 1024, NULL, 1, NULL);
    // Start the scheduler
    vTaskStartScheduler();
}
void loop()
{
    // Empty. Things are done in my_main
}