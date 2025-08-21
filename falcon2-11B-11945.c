//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define GREEN_TIME 10
#define RED_TIME 10
#define YELLOW_TIME 3

typedef struct {
    bool isGreen;
    bool isRed;
    bool isYellow;
} TrafficLight;

TrafficLight createTrafficLight() {
    TrafficLight tl;
    tl.isGreen = false;
    tl.isRed = true;
    tl.isYellow = false;
    return tl;
}

void updateTrafficLight(TrafficLight *tl) {
    if (tl->isGreen &&!tl->isRed &&!tl->isYellow) {
        tl->isGreen = false;
        tl->isRed = true;
        tl->isYellow = true;
    } else if (!tl->isGreen && tl->isRed &&!tl->isYellow) {
        tl->isGreen = true;
        tl->isRed = false;
        tl->isYellow = false;
    } else if (tl->isGreen && tl->isRed && tl->isYellow) {
        tl->isGreen = false;
        tl->isRed = true;
        tl->isYellow = false;
    } else if (!tl->isGreen &&!tl->isRed && tl->isYellow) {
        tl->isGreen = true;
        tl->isRed = false;
        tl->isYellow = false;
    }
}

int main() {
    srand(time(NULL));
    TrafficLight tl = createTrafficLight();
    printf("Green light on\n");
    for (int i = 0; i < 1000; i++) {
        updateTrafficLight(&tl);
        printf("Green light off\n");
        printf("Red light on\n");
        printf("Yellow light on\n");
        printf("Yellow light off\n");
        printf("Red light off\n");
        printf("Green light on\n");
    }
    return 0;
}