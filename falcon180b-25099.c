//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_CHANGE_DELAY 5
#define PEDESTRIAN_CROSSING_DELAY 10

int main() {
    int currentLight = RED_LIGHT;
    int pedestrianCrossing = 0;
    time_t startTime;
    time_t currentTime;

    srand(time(NULL));
    startTime = time(NULL);

    while (1) {
        currentTime = time(NULL);
        if (currentLight == RED_LIGHT) {
            if (pedestrianCrossing == 0) {
                printf("Traffic light is red\n");
            } else {
                printf("Pedestrians are crossing\n");
            }
        } else if (currentLight == YELLOW_LIGHT) {
            printf("Traffic light is yellow\n");
        } else if (currentLight == GREEN_LIGHT) {
            if (pedestrianCrossing == 0) {
                printf("Traffic light is green\n");
            } else {
                printf("Pedestrians are crossing\n");
            }
        }

        if (currentLight == RED_LIGHT) {
            pedestrianCrossing = 0;
        } else if (currentLight == GREEN_LIGHT && pedestrianCrossing == 0) {
            pedestrianCrossing = 1;
            printf("Pedestrians are crossing\n");
        }

        if (difftime(currentTime, startTime) >= LIGHT_CHANGE_DELAY) {
            if (currentLight == RED_LIGHT) {
                currentLight = GREEN_LIGHT;
            } else if (currentLight == GREEN_LIGHT) {
                currentLight = YELLOW_LIGHT;
            } else if (currentLight == YELLOW_LIGHT) {
                currentLight = RED_LIGHT;
            }
            startTime = currentTime;
        }

        if (difftime(currentTime, startTime) >= PEDESTRIAN_CROSSING_DELAY) {
            pedestrianCrossing = 0;
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}