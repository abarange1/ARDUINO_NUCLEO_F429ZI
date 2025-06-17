// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include "event_groups.h"

float Vpot;
int val = 1;
uint32_t duree;
EventGroupHandle_t eflags;

void my_CCA()
{
    static uint32_t start;

    if (digitalRead(PF14))
    {
        start = millis();
    }
    else
    {
        duree = millis() - start;
        xEventGroupSetBitsFromISR(eflags, 0x01, NULL);

        if (duree > 100)
        {
            val = -val;
        }
        else{

        }
    }
}

void main_consommateur(void *)
{
    uint32_t flag_read;

    while (1)
    {
        flag_read = xEventGroupWaitBits(eflags, 0x01, true, false, -1);
        lcd_cls;
        lcd_locate(0, 10);
        lcd_printf("duree = %d", duree);
        duree = 0;
    }
}

void my_hwtimer_isr()
{
    int16_t sample;

    sample = analogRead(PF7);
    sample = sample - 2048;
    Vpot = analogRead(A0);
    sample = (float)sample * Vpot/4096.0 * val;
    sample = sample + 2048;

    if (sample > 4095)
    {
        sample = 4095;
    }
    else if (sample < 0)
    {
        sample = 0;
    }
    analogWrite(PA4, sample);

    
}

void my_main(void *)
{
    HardwareTimer tim(TIM1);

    analogReadResolution(12);
    analogWriteResolution(12);
    
    tim.attachInterrupt(&my_hwtimer_isr);
    tim.setOverflow(1000, MICROSEC_FORMAT);

    tim.resume();

    lcd_begin();

    while (true)
    {
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void setup()
{
    pinMode(PF7, INPUT_ANALOG);
    pinMode(PA4, OUTPUT);
    pinMode(A0, INPUT_ANALOG);
    pinMode(PF14, INPUT_PULLDOWN);

    attachInterrupt(PF14, my_CCA, CHANGE);

    eflags = xEventGroupCreate();

    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    xTaskCreate(main_consommateur, "main_consommateur", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
