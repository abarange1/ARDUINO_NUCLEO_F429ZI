// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include <STM32_CAN.h>
#include "event_groups.h"

STM32_CAN my_can(CAN1, ALT_2);

void my_scrut(void *)
{
    CAN_message_t rx_message;
    my_can.setMBFilterProcessing(MB0, 0x240, 0x7F9, STD);

    while(true)
    {
        if (my_can.read(rx_message))
        {
            if ((rx_message.id == 0x240) && (rx_message.buf[0] == 0x01))
            {
                digitalWrite(D5, 0);
                digitalWrite(D8, 1);
                digitalWrite(D9, 1);
            }
            if ((rx_message.id == 0x242) && (rx_message.buf[0] == 0x01))
            {
                digitalWrite(D8, 0);
                digitalWrite(D5, 1);
                digitalWrite(D9, 1);
            }
            if ((rx_message.id == 0x244) && (rx_message.buf[0] == 0x01))
            {
                digitalWrite(D9, 0);
                digitalWrite(D5, 1);
                digitalWrite(D8, 1);
            }
            if ((rx_message.id == 0x246))
            {
                digitalWrite(D5, 1);
                digitalWrite(D8, 1);
                digitalWrite(D9, 1);
            }
            
        }
    }
}

void my_main(void *)
{

    while (true)
    {
  
        vTaskDelay(50 / portTICK_PERIOD_MS);
    }
}

void setup()
{
    my_can.begin();
    my_can.setBaudRate(1000000);
    pinMode(D5, OUTPUT);
    digitalWrite(D5, 1);
    pinMode(D8, OUTPUT);
    digitalWrite(D8, 1);
    pinMode(D9, OUTPUT);
    digitalWrite(D9, 1);

    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    xTaskCreate(my_scrut, "my_scrut", 1024, NULL, 1, NULL);


    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
