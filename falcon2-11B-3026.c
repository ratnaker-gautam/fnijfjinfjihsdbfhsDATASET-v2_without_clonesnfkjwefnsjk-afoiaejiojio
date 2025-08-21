//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: cheerful
#include <stdio.h>
#include <stdbool.h>
#include <time.h>

typedef struct {
    bool red, yellow, green;
} TrafficLight;

void initializeTrafficLight(TrafficLight* light) {
    light->red = true;
    light->yellow = false;
    light->green = false;
}

void setTrafficLight(TrafficLight* light, bool red, bool yellow, bool green) {
    light->red = red;
    light->yellow = yellow;
    light->green = green;
}

void updateTrafficLight(TrafficLight* light) {
    if (light->red) {
        printf("Red light!\n");
    } else if (light->yellow) {
        printf("Yellow light!\n");
    } else {
        printf("Green light!\n");
    }
}

void changeTrafficLight(TrafficLight* light) {
    if (light->red) {
        setTrafficLight(light, false, true, false);
    } else if (light->yellow) {
        setTrafficLight(light, false, false, true);
    } else {
        setTrafficLight(light, true, false, false);
    }
}

int main() {
    srand(time(NULL));

    TrafficLight light = { false, false, false };
    initializeTrafficLight(&light);

    while (true) {
        updateTrafficLight(&light);
        changeTrafficLight(&light);
        printf("\n");
    }

    return 0;
}