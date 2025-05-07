// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include "my_header.h"



typedef enum {appui, relache} etat_type;


bool automate_UP()
{
    static etat_type etat = relache;
    static bool UP = 0;
    

    switch (etat)
    {
        case relache:
            if (digitalRead(PC3) == 0)
            {
                UP  = 0;
                etat = appui;
            }
        break;

        case appui:
            if (digitalRead(PC3) == 1)
            {
                UP  = 1;
                etat = relache;
            }
        break;

        default:
            break;
    }
    lcd_locate(0,10);
    lcd_printf("UP=%d", UP);
    return  UP;
  
}


bool automate_DOWN()
{
    static etat_type etat = relache;
    static bool DOWN = 0;
    
    switch (etat)
    {
        case relache:
            if (digitalRead(PD11) == 0)
            {
                
                DOWN  = 0;
                etat = appui;
            }
        break;

        case appui:
            if (digitalRead(PD11) == 1)
            {
                
                DOWN  = 1;
                etat = relache;
            }
        break;

        default:
            break;
    }
    lcd_locate(0,20);
    lcd_printf("DOWN=%d", DOWN);
    return  DOWN;

}


bool automate_DROITE()
{
    static etat_type etat = relache;
    static bool DROITE = 0;
    
    switch (etat)
    {
        case relache:
            if (digitalRead(PF10) == 0)
            {
                DROITE  = 0;
                etat = appui;
            }
        break;

        case appui:
            if (digitalRead(PF10) == 1)
            {
                DROITE  = 1;
                etat = relache;
            }
        break;

        default:
            break;
    }
    lcd_locate(50,10);
    lcd_printf("DROITE=%d", DROITE);
    return  DROITE;

}


bool automate_GAUCHE()
{
    static etat_type etat = relache;
    static bool GAUCHE = 0;
    
    switch (etat)
    {
        case relache:
            if (digitalRead(PF5) == 0)
            {
                GAUCHE  = 0;
                etat = appui;
            }
        break;

        case appui:
            if (digitalRead(PF5) == 1)
            {
                GAUCHE  = 1;
                etat = relache;
            }
        break;

        default:
            break;
    }
    lcd_locate(50,20);
    lcd_printf("GAUCHE=%d", GAUCHE);
    return  GAUCHE;

}

typedef enum {depart, d1, d2, d3, d4, d5, victoire, attd0, attd1, attd2, attd3, attd4, reset} etat_jeu;

bool automate_jeu(bool up, bool down, bool left, bool right)
{
    static etat_jeu etat = depart;

    switch(etat)
    {
        case depart:
            digitalWrite(PB0, 1);
            if (left == 1)
            {
                digitalWrite(PB0, 0);
                etat = attd0;
            }
            break;
        
        case attd0:
            if (right == 0 && left == 0 && up == 0 && down == 0)
            {
                etat = d1;
            }
            break;

        case d1:
            if (right == 1)
            {
                etat = attd1;

            }
            else if (left == 1 || up == 1 || down == 1)
            {
                etat = reset;
            }
            break;

        case attd1:
            if (right == 0 && left == 0 && up == 0 && down == 0)
            {
                etat = d2;
            }
            break;
        
        case d2:
            if (up == 1)
            {
                etat = attd2;
            }
            else if (left == 1 || right == 1 || down == 1)
            {
                etat = reset;
            }
            break;

        case attd2:
            if (right == 0 && left == 0 && up == 0 && down == 0)
            {
                etat = d3;
            }
            break;

        case d3:
            if (down == 1)
            {
                etat = attd3;

            }
            else if (left == 1 || up == 1 || right == 1)
            {
                etat = reset;
            }
            break;

        case attd3:
            if (right == 0 && left == 0 && up == 0 && down == 0)
            {
                etat = d4;
            }
            break;
        
        case d4:
            if (right == 1)
            {
                etat = attd4;
            }
            else if (left == 1 || up == 1 || down == 1)
            {
                etat = reset;
            }
            break;
        
        case attd4:
            if (right == 0 && left == 0 && up == 0 && down == 0)
            {
                etat = victoire;
            }
            break;
        
        case reset:
            if (right == 0 && left == 0 && up == 0 && down == 0)
            {
                etat = depart;
            }
            break;

        case victoire:
            digitalWrite(PB0, 1);
            digitalWrite(PB7, 1);
            digitalWrite(PB14, 1);
            vTaskDelay(5000);
            digitalWrite(PB0, 0);
            digitalWrite(PB7, 0);
            digitalWrite(PB14, 0);
            etat = depart;
            break;


        default:
            etat = depart;
            break;
            


    }
}



void my_main(void *)
{
    bool right = false, up = false, center = false, left = false, down = false;
    bool gagne = false;
    // Setup the LCD display
    lcd_begin();
    pinMode (PC3, INPUT_PULLDOWN);
    pinMode (PD11, INPUT_PULLDOWN);
    pinMode (PF10, INPUT_PULLDOWN);
    pinMode (PF14, INPUT_PULLDOWN);
    pinMode (PF5, INPUT_PULLDOWN);
    pinMode (PB0, OUTPUT);
    pinMode (PB7, OUTPUT);

    while (true)
    {
        automate_DOWN();
        automate_UP();
        automate_DROITE();
        automate_GAUCHE();
        
        right = automate_DROITE();
        up = automate_UP();
        left = automate_GAUCHE();
        down = automate_DOWN();

        gagne = automate_jeu(up, down, left, right);

        vTaskDelay(100);
        

    }
}

void setup()
{
    xTaskCreate(my_main, "my_main", 1024, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();
}

void loop()
{
    // Empty. Things are done in my_main
}
