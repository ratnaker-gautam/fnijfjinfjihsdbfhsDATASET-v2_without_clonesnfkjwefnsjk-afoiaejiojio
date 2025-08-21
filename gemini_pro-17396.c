//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>

#define RED 0x00
#define YELLOW 0x01
#define GREEN 0x02
#define OFF 0x03

void initTrafficLight(uint8_t *trafficLight) {
    *trafficLight = RED;
}

void displayTrafficLight(uint8_t trafficLight) {
    switch (trafficLight) {
        case RED:
            printf("RED\n");
            break;
        case YELLOW:
            printf("YELLOW\n");
            break;
        case GREEN:
            printf("GREEN\n");
            break;
        case OFF:
            printf("OFF\n");
            break;
    }
}

void controlTrafficLight(uint8_t *trafficLight) {
    while (1) {
        displayTrafficLight(*trafficLight);

        switch (*trafficLight) {
            case RED:
                sleep(5);
                *trafficLight = YELLOW;
                break;
            case YELLOW:
                sleep(2);
                *trafficLight = GREEN;
                break;
            case GREEN:
                sleep(3);
                *trafficLight = RED;
                break;
            case OFF:
                break;
        }
    }
}

int main() {
    uint8_t trafficLight;

    initTrafficLight(&trafficLight);
    controlTrafficLight(&trafficLight);

    return 0;
}