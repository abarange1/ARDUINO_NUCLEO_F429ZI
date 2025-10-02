// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include "event_groups.h"
#include <SPI.h>

EventGroupHandle_t eflags;
SPIClass my_spi(PE6, PE5, PE2);
char setup_array[12][3] = {{0x01, 0x00, 0x04}, {0x02, 0x00, 0x02}, {0x03, 0x00, 0x76}, {0x04, 0x00, 0x90}, {0x05, 0x00, 0x08}, {0x06, 0x00, 0x0F}, {0xA5, 0x00, 0x88}, {0xA6, 0x00, 0x88}, {0xA7, 0x00, 0x88}, {0xA8, 0x00, 0x88}, {0xA9, 0x00, 0x88}, {0xC1, 0x00, 0x02}};
char read_status_MOSI[3] = {0x00, 0x80, 0xFF};
char read_status_MISO[3];
uint8_t buf_MOSI[122];
uint8_t buf_MISO[122];
int16_t pixels[60];
float new_pixels[60];
int16_t my_max;
int16_t my_min;
float value;

void my_callback(void)
{
    xEventGroupSetBitsFromISR(eflags, 0x01, NULL);
}

void my_main(void *)
{

    
    pinMode(PE4, OUTPUT);
    digitalWrite(PE4, HIGH);
    pinMode(PD12, INPUT);
    attachInterrupt(PD12, my_callback, FALLING);

    for (int i = 0; i < 122; i++)
    {
        buf_MOSI[i] = 0xFF;
    }
    buf_MOSI[0] = 0x10;
    buf_MOSI[1] = 0x80;

    for (int i = 0; i < 12; i++)
    {
        digitalWrite(PE4, LOW);
        my_spi.transfer(setup_array[i], 3, SPI_TRANSMITONLY);
        digitalWrite(PE4, HIGH);
    }
    vTaskDelay(200);
    digitalWrite(PE4, LOW);
    my_spi.transfer(read_status_MOSI, read_status_MISO, 3);
    digitalWrite(PE4, HIGH);

    while (true)
    {
        xEventGroupWaitBits(eflags, 0x01, true, false, -1);
        digitalWrite(PE4, LOW);
        my_spi.transfer(buf_MOSI, buf_MISO, 122);
        digitalWrite(PE4, HIGH);
        for (int i = 0; i < 60; i++)
        {
            pixels[i] = (int16_t)buf_MISO[2 * i + 2] << 8 | (int16_t)buf_MISO[2 * i + 3];
            if (my_min > pixels[i])
            {
                my_min = pixels[i];
            }
            if (my_max < pixels[i])
            {
                my_max = pixels[i];
            }
        }

        Serial.println("St\n");
        for (int i = 0; i < 60; i++)
        {
            // if (pixels[i] < 0)
            // {
            //     Serial.println("0.000\n");
            // }
            // else
            // {
            //     Serial.println("1.000\n");
            // }
            value = ((float)pixels[i] - (float)my_min)/((float)my_max - (float)my_min);
            Serial.printf("%.3f\n", value);
        }   

        vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}

void setup()
{
    eflags = xEventGroupCreate();
    Serial.begin(115200);
    SPISettings settings(100000, MSBFIRST, SPI_MODE0);
    my_spi.begin();
    my_spi.beginTransaction(settings);

    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
