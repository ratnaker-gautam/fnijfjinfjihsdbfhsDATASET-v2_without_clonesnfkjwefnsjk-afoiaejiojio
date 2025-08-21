//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 20
#define PEDESTRIAN_TIME 15
#define TOTAL_TIME (RED_TIME + YELLOW_TIME + GREEN_TIME + PEDESTRIAN_TIME)

int main() {
    int current_light = RED_LIGHT;
    int next_light = GREEN_LIGHT;
    int pedestrian_light = PEDESTRIAN_LIGHT;
    int total_time = TOTAL_TIME;
    int red_time = RED_TIME;
    int yellow_time = YELLOW_TIME;
    int green_time = GREEN_TIME;
    int pedestrian_time = PEDESTRIAN_TIME;
    int time_left;
    int i;

    srand(time(NULL));

    printf("Traffic light controller started.\n");

    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light on. Pedestrian light off.\n");
                time_left = red_time;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light on. Pedestrian light flashing.\n");
                time_left = yellow_time;
                break;
            case GREEN_LIGHT:
                printf("Green light on. Pedestrian light off.\n");
                time_left = green_time;
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light on. Vehicle lights off.\n");
                time_left = pedestrian_time;
                break;
        }

        for (i = 0; i < time_left; i++) {
            printf(".");
            fflush(stdout);
            usleep(100000);
        }

        printf("\n");

        if (next_light == RED_LIGHT) {
            printf("Switching to red light.\n");
        } else if (next_light == YELLOW_LIGHT) {
            printf("Switching to yellow light.\n");
        } else if (next_light == GREEN_LIGHT) {
            printf("Switching to green light.\n");
        } else if (next_light == PEDESTRIAN_LIGHT) {
            printf("Switching to pedestrian light.\n");
        }

        current_light = next_light;
        next_light = (current_light + 1) % 4;

        time_left = total_time;
    }

    return 0;
}