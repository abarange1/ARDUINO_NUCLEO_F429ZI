// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"

void my_hwtimer_isr()
{
    int16_t sample;
    sample = analogRead(PF7);
    analogWrite(PA4, sample);
}

void my_main(void *)
{
    HardwareTimer tim(TIM1);

    analogReadResolution(12);
    analogWriteResolution(12);
    
    tim.attachInterrupt(&my_hwtimer_isr);
    tim.setOverflow(5000, MICROSEC_FORMAT);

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


    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
