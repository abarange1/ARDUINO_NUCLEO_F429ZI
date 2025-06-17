#ifndef RGB_H
#define RGB_H

#include "couleur.h"
#include <Arduino.h>


class RGB
{
    public:
        RGB()
        {
            pinMode(PE11, OUTPUT); // Rouge
            pinMode(PD15, OUTPUT); // Vert
            pinMode(PF12, OUTPUT); // Bleu
        }

        void LEDon(T_couleur value)
        {
            if(value == rouge)
            {
                digitalWrite(PE11, 0);
                digitalWrite(PD15, 1);
                digitalWrite(PF12, 1);
            }

            else if(value == vert)
            {
                digitalWrite(PE11, 1);
                digitalWrite(PD15, 0);
                digitalWrite(PF12, 1);
            }

            else if(value == bleu)
            {
                digitalWrite(PE11, 1);
                digitalWrite(PD15, 1);
                digitalWrite(PF12, 0);
            }

            else
            {
                digitalWrite(PE11, 1);
                digitalWrite(PD15, 1);
                digitalWrite(PF12, 1);
            }
        }

        void LEDoff(void)
        {
            digitalWrite(PE11, 1);
            digitalWrite(PD15, 1);
            digitalWrite(PF12, 1);
        }

    private:
};

#endif