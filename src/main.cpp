// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"

float Vpot;
int val = 1;

void my_CCA()
{
    if (digitalRead(PF14))
    {
        val = -val;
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


    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
