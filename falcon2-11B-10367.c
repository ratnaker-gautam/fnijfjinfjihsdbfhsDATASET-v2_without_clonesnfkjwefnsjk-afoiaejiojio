//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int color;
    int state;
} TrafficLight;

void initializeTrafficLight(TrafficLight* light) {
    light->color = 0;
    light->state = 0;
}

void updateTrafficLight(TrafficLight* light) {
    light->state = 1;
}

void setTrafficLightColor(TrafficLight* light, int color) {
    light->color = color;
}

int getTrafficLightColor(TrafficLight* light) {
    return light->color;
}

int main() {
    TrafficLight redLight, yellowLight, greenLight;

    initializeTrafficLight(&redLight);
    initializeTrafficLight(&yellowLight);
    initializeTrafficLight(&greenLight);

    setTrafficLightColor(&redLight, 1);
    setTrafficLightColor(&yellowLight, 2);
    setTrafficLightColor(&greenLight, 3);

    while (true) {
        printf("Red: %d, Yellow: %d, Green: %d\n", getTrafficLightColor(&redLight), getTrafficLightColor(&yellowLight), getTrafficLightColor(&greenLight));
        if (getTrafficLightColor(&redLight) == 1) {
            updateTrafficLight(&redLight);
            setTrafficLightColor(&redLight, 0);
        }
        if (getTrafficLightColor(&yellowLight) == 2) {
            updateTrafficLight(&yellowLight);
            setTrafficLightColor(&yellowLight, 0);
        }
        if (getTrafficLightColor(&greenLight) == 3) {
            updateTrafficLight(&greenLight);
            setTrafficLightColor(&greenLight, 0);
        }
    }

    return 0;
}