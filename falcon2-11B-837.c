//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    char color;
    int time;
} LightState;

typedef struct {
    LightState red;
    LightState yellow;
    LightState green;
} TrafficLight;

void initializeTrafficLight(TrafficLight* tl) {
    tl->red = (LightState){ 'R', 10 };
    tl->yellow = (LightState){ 'Y', 5 };
    tl->green = (LightState){ 'G', 10 };
}

void updateTrafficLight(TrafficLight* tl) {
    if (tl->red.time == 0) {
        tl->green.time = 10;
        tl->red.time = 10;
        tl->yellow.time = 5;
    } else {
        tl->red.time -= 1;
        tl->yellow.time -= 1;
        tl->green.time -= 1;
    }
}

void displayTrafficLight(TrafficLight* tl) {
    printf("%c %d\n", tl->red.color, tl->red.time);
    printf("%c %d\n", tl->yellow.color, tl->yellow.time);
    printf("%c %d\n", tl->green.color, tl->green.time);
}

int main() {
    TrafficLight tl;
    initializeTrafficLight(&tl);

    while (true) {
        updateTrafficLight(&tl);
        displayTrafficLight(&tl);
        printf("\n");
        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}