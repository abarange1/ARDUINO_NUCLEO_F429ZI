// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"
#include <WiFiEspAT.h>
#include "HardwareSerial.h"
#include "Temperature_LM75_Derived.h"

Generic_LM75 Temp;

void my_main(void *)
{
    
    HardwareSerial click_serial(PD6, PD5);
    WiFiUDP srv_socket;
    char buffer_rx[64];
    char buffer_tx[64];
    IPAddress ct_addr;
    uint16_t ct_port;

    click_serial.begin(115200);
    WiFi.init(click_serial);
    WiFi.begin("Wi-Fi_HB8", "password");

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(1000);
    }
    lcd_begin();
    lcd_cls();
    lcd_locate(0, 10);
    lcd_printf("IP: %s", WiFi.localIP().toString().c_str());
    lcd_locate(0, 20);
    lcd_printf("Mask: %s", WiFi.subnetMask().toString().c_str());
    lcd_locate(0, 30);
    lcd_printf("Gw: %s", WiFi.gatewayIP().toString().c_str());

    srv_socket.begin(4321);

    while (true)
    {

        while (srv_socket.parsePacket() == 0)
        {vTaskDelay(100);}

        int len = srv_socket.read(buffer_rx, 64-1);
        buffer_rx[len] = '\0';
        ct_addr = srv_socket.remoteIP();
        ct_port = srv_socket.remotePort();

        if (strstr(buffer_rx, "GetTmp"))
        {
            sprintf(buffer_tx, "GetTmp%.2f", Temp.readTemperatureC());

            srv_socket.beginPacket(ct_addr, ct_port);
            srv_socket.write(buffer_tx, strlen(buffer_tx));
            srv_socket.endPacket();
        
        }
        else if (strstr(buffer_rx, "GetPot"))
        {
            float Pot = analogRead(A0) / 4095.0; 
            sprintf(buffer_tx, "GetPot%.2f", Pot);

            srv_socket.beginPacket(ct_addr, ct_port);
            srv_socket.write(buffer_tx, strlen(buffer_tx));
            srv_socket.endPacket();
            
        }
        else
        {
            lcd_printf("%s", buffer_rx);
        }

        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void setup()
{
    pinMode(A0, INPUT_ANALOG);
    analogReadResolution(12);

    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
