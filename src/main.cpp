// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include "couleur.h"
#include "RGB.h"
#include "event_groups.h"

uint8_t numero_tour = 1;
RGB rgb;
T_couleur LedSequence[50];
T_couleur couleur_lue;
EventGroupHandle_t eflags;

void serialEvent()
{
    char recu;
    recu = Serial.read();

    if (recu == 'r')
    {
        couleur_lue = rouge;
    }
    else if (recu == 'v')
    {
        couleur_lue = vert;
    }
    else if (recu == 'b')
    {
        couleur_lue = bleu;
    }

    if ((recu == 'r') || (recu == 'v') || (recu == 'b'))
    {
        xEventGroupSetBits(eflags, 0x01);
    }
}

void main_producteur(void *)
{
    Serial.begin(115200, SERIAL_8N1);

    while (true)
    {
        serialEventRun();
        vTaskDelay(50);
    }
}

void my_main(void *)
{
    // Setup the LCD display
    lcd_begin();

    for (int i = 0; i < 50; i++)
    {
        LedSequence[i] = (T_couleur)(rand() % 3);
    }

    while (true)
    {

        if (numero_tour <= 50)
        {
            for (int i = 0; i < numero_tour; i++)
            {
                rgb.LEDon(LedSequence[i]);
                vTaskDelay(200);
                rgb.LEDoff();
                vTaskDelay(200);
            }

            for (int j = 0; j < numero_tour; j++)
            {
                uint32_t flag_read;
                flag_read = xEventGroupWaitBits(eflags, 0x01, pdTRUE, pdFALSE, -1);

                if (couleur_lue != LedSequence[j])
                {
                    numero_tour = 50;
                    break;
                }
            }
            numero_tour++;
        }
        else
        {
            numero_tour = 1;
        }
        lcd_cls();

        lcd_locate(0, 10);
        lcd_printf("dernier caractere = %c\n");

        vTaskDelay(50 / portTICK_PERIOD_MS);
    }
}

void setup()
{
    eflags = xEventGroupCreate();

    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);
    xTaskCreate(main_producteur, "main_producteur", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
