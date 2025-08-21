//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 20
#define PEDESTRIAN_TIME 15
#define TOTAL_TIME (RED_TIME + YELLOW_TIME + GREEN_TIME + PEDESTRIAN_TIME)

int main(void) {
    int current_light = RED_LIGHT;
    int time_left;

    srand(time(NULL));

    printf("Traffic Light Controller\n");

    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light is on\n");
                time_left = RED_TIME;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on\n");
                time_left = YELLOW_TIME;
                break;
            case GREEN_LIGHT:
                printf("Green light is on\n");
                time_left = GREEN_TIME;
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light is on\n");
                time_left = PEDESTRIAN_TIME;
                break;
        }

        if (time_left > 0) {
            printf("Time left: %d seconds\n", time_left);
            time_left--;
        } else {
            current_light++;
            if (current_light > PEDESTRIAN_LIGHT) {
                current_light = RED_LIGHT;
            }
            time_left = TOTAL_TIME;
        }

        sleep(1);
    }

    return 0;
}