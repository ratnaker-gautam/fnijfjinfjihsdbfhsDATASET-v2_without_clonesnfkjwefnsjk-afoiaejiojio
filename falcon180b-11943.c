//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20

int main() {
    int light_state = RED_LIGHT;
    int duration_counter = 0;
    int light_duration;

    printf("Traffic Light Controller\n");
    printf("Press any key to start\n");
    getchar();

    while (1) {
        switch (light_state) {
            case RED_LIGHT:
                printf("Red Light\n");
                light_duration = RED_LIGHT_DURATION;
                break;
            case YELLOW_LIGHT:
                printf("Yellow Light\n");
                light_duration = YELLOW_LIGHT_DURATION;
                break;
            case GREEN_LIGHT:
                printf("Green Light\n");
                light_duration = GREEN_LIGHT_DURATION;
                break;
        }

        duration_counter = 0;
        while (duration_counter < light_duration) {
            printf("Duration: %d\n", duration_counter);
            duration_counter++;
            sleep(1);
        }

        printf("\n");
        switch (light_state) {
            case RED_LIGHT:
                light_state = GREEN_LIGHT;
                break;
            case YELLOW_LIGHT:
                light_state = RED_LIGHT;
                break;
            case GREEN_LIGHT:
                light_state = YELLOW_LIGHT;
                break;
        }
    }

    return 0;
}