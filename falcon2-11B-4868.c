//Falcon2-11B DATASET v1.0 Category: Classical Circuit Simulator ; Style: retro
#include <stdio.h>

int main() {
    // Retro Circuit Simulator
    int transistor1 = 1;
    int transistor2 = 1;
    int transistor3 = 0;

    int switch1 = 0;
    int switch2 = 0;
    int switch3 = 0;

    int capacitor1 = 0;
    int capacitor2 = 0;
    int capacitor3 = 0;

    int resistor1 = 1;
    int resistor2 = 1;
    int resistor3 = 1;

    int led1 = 0;
    int led2 = 0;
    int led3 = 0;

    int clock = 0;
    int state = 0;

    while (1) {
        switch (clock) {
            case 0:
                if (state == 0) {
                    transistor1 = 1;
                    transistor2 = 0;
                    transistor3 = 0;
                    state = 1;
                } else {
                    transistor1 = 0;
                    transistor2 = 0;
                    transistor3 = 0;
                    state = 0;
                }
                break;

            case 1:
                if (state == 0) {
                    transistor1 = 1;
                    transistor2 = 1;
                    transistor3 = 0;
                    state = 2;
                } else {
                    transistor1 = 0;
                    transistor2 = 0;
                    transistor3 = 0;
                    state = 0;
                }
                break;

            case 2:
                if (state == 0) {
                    transistor1 = 0;
                    transistor2 = 1;
                    transistor3 = 0;
                    state = 3;
                } else {
                    transistor1 = 0;
                    transistor2 = 0;
                    transistor3 = 0;
                    state = 0;
                }
                break;

            case 3:
                if (state == 0) {
                    transistor1 = 0;
                    transistor2 = 0;
                    transistor3 = 1;
                    state = 4;
                } else {
                    transistor1 = 0;
                    transistor2 = 0;
                    transistor3 = 0;
                    state = 0;
                }
                break;

            case 4:
                if (state == 0) {
                    transistor1 = 0;
                    transistor2 = 0;
                    transistor3 = 0;
                    state = 5;
                } else {
                    transistor1 = 0;
                    transistor2 = 0;
                    transistor3 = 0;
                    state = 0;
                }
                break;

            case 5:
                if (state == 0) {
                    transistor1 = 0;
                    transistor2 = 0;
                    transistor3 = 0;
                    state = 0;
                } else {
                    transistor1 = 0;
                    transistor2 = 0;
                    transistor3 = 0;
                    state = 0;
                }
                break;

            default:
                break;
        }

        clock++;
    }

    return 0;
}