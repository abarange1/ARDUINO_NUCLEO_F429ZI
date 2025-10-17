// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include "event_groups.h"
#include <STM32_CAN.h>
#define LEFT 0x02
#define RIGHT 0x10
#define UP 0x08
#define DOWN 0x01
#define CENTER 004
EventGroupHandle_t eflags;
uint32_t flags;
STM32_CAN my_can(CAN1, ALT_2);

void main_tx(void *)
{
    CAN_message_t tx_message_jog;
    tx_message_jog.id = 0x790;
    tx_message_jog.flags.remote = 1;
    tx_message_jog.len = 0;
    tx_message_jog.buf[0] = 0x00;

    while (true)
    {
        my_can.write(tx_message_jog);
        vTaskDelay(200 / portTICK_PERIOD_MS);
    }
}

void main_rx(void *)
{
    CAN_message_t rx_message_jog;
    rx_message_jog.id = 0x791;
    rx_message_jog.flags.remote = 0;
    rx_message_jog.len = 1;
    rx_message_jog.buf[1];

    while (true)
    {
        if (my_can.read(rx_message_jog))
        {
            lcd_cls();
            lcd_locate(0, 10);
            switch (rx_message_jog.buf[0])
            {
            case LEFT:
                lcd_printf("LEFT");
                xEventGroupSetBits(eflags, 0x10);
                break;
            case RIGHT:
                lcd_printf("RIGHT");
                xEventGroupSetBits(eflags, 0x01);
                break;
            case UP:
                lcd_printf("UP");
                break;
            case DOWN:
                lcd_printf("DOWN");
                break;
            case CENTER:
                lcd_printf("CENTER");
                break;

            default:
                break;
            }
        }
        vTaskDelay(25 / portTICK_PERIOD_MS);
    }
}

void my_main(void *)
{
    uint16_t motif;
    int j = 0;
    CAN_message_t tx_message_bar;
    tx_message_bar.id = 0x7B0;
    tx_message_bar.flags.remote = 0;
    tx_message_bar.len = 2;
    lcd_begin();

    while (true)
    {
        flags = xEventGroupWaitBits(eflags, 0x11, pdTRUE, pdFALSE, -1);
        if ((flags & 0x01) == 0x10)
        {
            j = j - 1;
            if (j < 0)
                j = 9;
        }
        if ((flags & 0x10) == 0x01)
        {
            j = j + 1;
            if (j > 9)
                j = 0;
        }
        
        motif = 0x0001 << j;
        tx_message_bar.buf[0] = (uint8_t)(motif >> 8);
        tx_message_bar.buf[1] = (uint8_t)(motif & 0x00FF);
        my_can.write(tx_message_bar);
    }
}

void setup()
{
    my_can.begin();
    my_can.setBaudRate(1000000);
    eflags = xEventGroupCreate();
    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    xTaskCreate(main_tx, "main_tx", 1024, NULL, 1, NULL);
    xTaskCreate(main_rx, "main_rx", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
