//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define LIGHT_DELAY 3 // seconds
#define PEDESTRIAN_DELAY 10 // seconds

int light = RED_LIGHT;
int pedestrian_light = RED_LIGHT;

void change_light() {
    if (light == RED_LIGHT) {
        light = GREEN_LIGHT;
        pedestrian_light = RED_LIGHT;
    } else if (light == GREEN_LIGHT) {
        light = YELLOW_LIGHT;
        pedestrian_light = RED_LIGHT;
    } else {
        light = RED_LIGHT;
        pedestrian_light = GREEN_LIGHT;
    }
}

void pedestrian_crossing() {
    if (pedestrian_light == RED_LIGHT) {
        printf("Pedestrians waiting to cross.\n");
        sleep(PEDESTRIAN_DELAY);
        pedestrian_light = GREEN_LIGHT;
        printf("Pedestrians crossing.\n");
        sleep(LIGHT_DELAY);
        pedestrian_light = RED_LIGHT;
        printf("Pedestrians finished crossing.\n");
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        change_light();
        printf("Current light: %d\n", light);
        sleep(LIGHT_DELAY);

        if (rand() % 2 == 0) {
            pedestrian_crossing();
        }
    }

    return 0;
}