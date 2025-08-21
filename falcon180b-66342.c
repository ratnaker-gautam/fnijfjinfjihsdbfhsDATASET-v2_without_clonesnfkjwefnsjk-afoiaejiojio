//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define LIGHT_DURATION 5
#define PEDESTRIAN_LIGHT_DURATION 15

int main() {
    int light = RED_LIGHT;
    int pedestrianLight = RED_LIGHT;
    int countdown = 0;

    while (1) {
        if (light == RED_LIGHT) {
            countdown = LIGHT_DURATION;
            printf("Sherlock Holmes says: The traffic light is red.\n");
        } else if (light == YELLOW_LIGHT) {
            countdown = 1;
            printf("Sherlock Holmes says: The traffic light is yellow.\n");
        } else {
            countdown = LIGHT_DURATION;
            printf("Sherlock Holmes says: The traffic light is green.\n");
        }

        if (pedestrianLight == RED_LIGHT) {
            countdown = PEDESTRIAN_LIGHT_DURATION;
            printf("Sherlock Holmes says: The pedestrian light is red.\n");
        } else if (pedestrianLight == YELLOW_LIGHT) {
            countdown = 1;
            printf("Sherlock Holmes says: The pedestrian light is yellow.\n");
        } else {
            countdown = PEDESTRIAN_LIGHT_DURATION;
            printf("Sherlock Holmes says: The pedestrian light is green.\n");
        }

        if (countdown > 0) {
            printf("Sherlock Holmes says: The traffic light will change in %d seconds.\n", countdown);
            printf("Sherlock Holmes says: Pedestrians, please wait.\n");
            countdown--;
        } else {
            if (light == RED_LIGHT) {
                light = GREEN_LIGHT;
            } else if (light == GREEN_LIGHT) {
                light = YELLOW_LIGHT;
            } else {
                light = RED_LIGHT;
            }

            if (pedestrianLight == RED_LIGHT) {
                pedestrianLight = GREEN_LIGHT;
            } else if (pedestrianLight == GREEN_LIGHT) {
                pedestrianLight = YELLOW_LIGHT;
            } else {
                pedestrianLight = RED_LIGHT;
            }

            printf("\n");
        }

        sleep(1);
    }

    return 0;
}