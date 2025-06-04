// Copyright (c) 2024 Antoine TRAN TAN

#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <C12832.h>
#include <string>
#include <map>
#include "event_groups.h"

#define LED PE11
#define CENTER PF14

EventGroupHandle_t eflags;
#define SEQ_READY_FLAG (1 << 0)

// Tableau pour stocker la séquence
char sequence[6]; // max 5 + '\0'
int seq_index = 0;
unsigned long last_press_time = 0;

// Dictionnaire Morse
std::map<std::string, char> dico = {
    {"01", 'A'}, {"1000", 'B'}, {"1010", 'C'}, {"100", 'D'},
    {"0", 'E'}, {"0010", 'F'}, {"110", 'G'}, {"0000", 'H'},
    {"00", 'I'}, {"0111", 'J'}, {"101", 'K'}, {"0100", 'L'},
    {"11", 'M'}, {"10", 'N'}, {"111", 'O'}, {"0110", 'P'},
    {"1101", 'Q'}, {"010", 'R'}, {"000", 'S'}, {"1", 'T'},
    {"001", 'U'}, {"0001", 'V'}, {"011", 'W'}, {"1001", 'X'},
    {"1011", 'Y'}, {"1100", 'Z'}
};

typedef enum {attente, mesure} etat_type;
etat_type etat_bouton = attente;

unsigned long t_debut = 0;
bool btn_precedent = false;
char appui = '\0'; // '0' pour court, '1' pour long

void main_producteur(void *)
{
    while (true)
    {
        bool etat = digitalRead(CENTER);

        switch (etat_bouton)
        {
        case attente:
            if (etat && !btn_precedent)
            {
                t_debut = millis();
                etat_bouton = mesure;
            }
            break;

        case mesure:
            if (!etat && btn_precedent)
            {
                unsigned long duree = millis() - t_debut;
                if (duree >= 100 && duree < 500)
                {
                    appui = '0'; // court
                }
                else if (duree >= 500)
                {
                    appui = '1'; // long
                }
                else
                {
                    appui = '\0'; // bruit ou rebond
                }

                if (appui != '\0')
                {
                    if (seq_index < 5)
                    {
                        sequence[seq_index++] = appui;
                        last_press_time = millis();
                    }
                }

                etat_bouton = attente;
            }
            break;
        }

        btn_precedent = etat;
        vTaskDelay(5 / portTICK_PERIOD_MS);
    }
}

void main_led(void *)
{
    char derniere = '\0';
    unsigned long derniere_maj = 0;

    while (true)
    {
        if (appui != derniere && appui != '\0')
        {
            derniere = appui;
            derniere_maj = millis();

            digitalWrite(LED, LOW);
            if (appui == '0')
                vTaskDelay(250 / portTICK_PERIOD_MS);
            else
                vTaskDelay(1500 / portTICK_PERIOD_MS);
            digitalWrite(LED, HIGH);
        }
        else if (millis() - derniere_maj > 100)
        {
            appui = '\0'; // reset l'état d'affichage
        }

        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}

void main_consommateur(void *)
{
    while (true)
    {
        if (seq_index > 0 && millis() - last_press_time > 2000)
        {
            sequence[seq_index] = '\0';
            seq_index = 0;
            xEventGroupSetBits(eflags, SEQ_READY_FLAG);
        }

        vTaskDelay(50 / portTICK_PERIOD_MS);
    }
}

void my_main(void *)
{
    lcd_begin();

    while (true)
    {
        lcd_cls();
        lcd_locate(0, 0);
        lcd_printf("Decodeur Morse...");

        xEventGroupWaitBits(eflags, SEQ_READY_FLAG, pdTRUE, pdFALSE, -1);

        lcd_cls();
        lcd_locate(0, 0);
        lcd_printf("Sequence : %s", sequence);

        std::string s(sequence);
        lcd_locate(0, 20);
        if (dico.count(s))
        {
            lcd_printf("Lettre : %c", dico[s]);
        }
        else
        {
            lcd_printf("Inconnu !");
        }

        vTaskDelay(3000 / portTICK_PERIOD_MS);
    }
}

void setup()
{
    pinMode(CENTER, INPUT_PULLDOWN);
    pinMode(LED, OUTPUT);
    digitalWrite(LED, HIGH);

    eflags = xEventGroupCreate();

    xTaskCreate(my_main, "main", 1024, NULL, 1, NULL);
    xTaskCreate(main_producteur, "prod", 1024, NULL, 2, NULL);
    xTaskCreate(main_led, "led", 1024, NULL, 2, NULL);
    xTaskCreate(main_consommateur, "cons", 1024, NULL, 2, NULL);

    vTaskStartScheduler();
}

void loop()
{
    // vide
}
