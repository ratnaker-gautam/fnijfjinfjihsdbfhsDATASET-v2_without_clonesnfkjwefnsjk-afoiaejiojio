//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int red;
    int yellow;
    int green;
    int cycle;
    int current;
} TrafficLight;

TrafficLight createTrafficLight() {
    TrafficLight tl;
    tl.red = 0;
    tl.yellow = 0;
    tl.green = 0;
    tl.cycle = 0;
    tl.current = 0;
    return tl;
}

void updateTrafficLight(TrafficLight *tl, int direction) {
    if (direction == 1) {
        if (tl->current == 1) {
            tl->green++;
        } else if (tl->current == 0) {
            tl->yellow++;
        } else {
            tl->red++;
        }
    } else if (direction == 2) {
        if (tl->current == 1) {
            tl->green--;
        } else if (tl->current == 0) {
            tl->yellow--;
        } else {
            tl->red--;
        }
    } else {
        printf("Invalid direction.\n");
        exit(1);
    }
    tl->current = (tl->current + tl->cycle) % 3;
}

void resetTrafficLight(TrafficLight *tl) {
    tl->red = 0;
    tl->yellow = 0;
    tl->green = 0;
    tl->cycle = 0;
    tl->current = 0;
}

int main() {
    TrafficLight tl = createTrafficLight();
    srand(time(NULL));
    int cycle = 5;
    while (1) {
        printf("%d %d %d\n", tl.red, tl.yellow, tl.green);
        updateTrafficLight(&tl, rand() % 3);
        if (cycle-- == 0) {
            resetTrafficLight(&tl);
            cycle = 5;
        }
        usleep(100000);
    }
    return 0;
}