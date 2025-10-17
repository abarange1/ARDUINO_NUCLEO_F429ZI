// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include <STM32_CAN.h>
#include "event_groups.h"

STM32_CAN my_can(CAN1, ALT_2);
uint8_t valeur_jog = 0;
int8_t valeur_codeur = 0;
EventGroupHandle_t eflags;

void my_scrut(void *)
{
    CAN_message_t rx_message;
    my_can.setMBFilterProcessing(MB0, 0x781, 0x7CF, STD);

    while(true)
    {
        if (my_can.read(rx_message))
        {
            if (rx_message.id == 0x791)
            {
                valeur_jog = rx_message.buf[0];
            }
            else if (rx_message.id == 0x7A1)
            {
                if ((int8_t)rx_message.buf[0] > valeur_codeur)
                {
                    xEventGroupSetBits(eflags, 0x08);
                }
            
                else if ((int8_t)rx_message.buf[0] < valeur_codeur)
                {
                    xEventGroupSetBits(eflags, 0x80);
                }
                valeur_codeur = rx_message.buf[0];
            }
        }
        
        vTaskDelay(25);
    }
}

void my_trame(void *)
{
    CAN_message_t tx_message_jog;
    tx_message_jog.id = 0x790;
    tx_message_jog.flags.remote = 1;
    tx_message_jog.len = 0;
    CAN_message_t tx_message_cod;
    tx_message_cod.id = 0x7A0;
    tx_message_cod.flags.remote = 1;
    tx_message_cod.len = 0;
    bool envoi_cod = true;
    

    while (true)
    {
        if (envoi_cod == true)
        {
            my_can.write(tx_message_cod);
        }
        else
        {
            my_can.write(tx_message_jog);
        }
        envoi_cod = !envoi_cod;
        vTaskDelay(100);
    }
}

void my_main(void *)
{
    lcd_begin();
    uint32_t flags;

    int n = 0;
    uint16_t motif = 0x0001;
    CAN_message_t tx_message_bar;
    tx_message_bar.id = 0x7B0;
    tx_message_bar.flags.remote = 0;
    tx_message_bar.len = 2;

    while (true)
    {
        flags = xEventGroupWaitBits(eflags, 0x88, pdTRUE, pdFALSE, -1);
        lcd_cls();
        lcd_locate(0, 10);
        lcd_printf("Jog : %02X", valeur_jog);
        lcd_locate(0, 20);
        lcd_printf("Cod : %d", valeur_codeur);

        if ((flags & 0x80) == 0x80)
        {
            n++;
            if (n > 9)
            {
                n = 0;
            }
        }
        if ((flags & 0x08) == 0x08)
        {
            n--;
            if (n < 0)
            {
                n = 9;
            }
        }

        motif = 0x3FF >> (10 - n);
        tx_message_bar.buf[0] = (uint8_t)((motif & 0xFF00) >> 8);
        tx_message_bar.buf[1] = (uint8_t)(motif & 0x00FF);
        my_can.write(tx_message_bar);


        vTaskDelay(50 / portTICK_PERIOD_MS);
    }
}

void setup()
{
    my_can.begin();
    my_can.setBaudRate(1000000);
    eflags = xEventGroupCreate();

    

    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    xTaskCreate(my_trame, "my_trame", 1024, NULL, 1, NULL);
    xTaskCreate(my_scrut, "my_scrut", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
