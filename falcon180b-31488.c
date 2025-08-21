//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

int main() {
    int current_light = RED_LIGHT;
    int pedestrian_light = RED_LIGHT;
    int light_cycle_time = 5; // in seconds
    int pedestrian_cycle_time = 10; // in seconds
    int cycle_count = 0;
    int pedestrian_cycle_count = 0;
    time_t start_time;
    time_t end_time;
    struct tm *current_time;

    srand(time(NULL));

    printf("Traffic Light Controller\n");
    printf("=======================\n");

    current_time = localtime(&start_time);
    printf("Current time: %s\n", asctime(current_time));

    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Current light: RED\n");
                printf("Pedestrian light: ");
                if (pedestrian_light == RED_LIGHT) {
                    printf("RED\n");
                } else {
                    printf("GREEN\n");
                }
                break;
            case YELLOW_LIGHT:
                printf("Current light: YELLOW\n");
                printf("Pedestrian light: ");
                if (pedestrian_light == RED_LIGHT) {
                    printf("RED\n");
                } else {
                    printf("GREEN\n");
                }
                break;
            case GREEN_LIGHT:
                printf("Current light: GREEN\n");
                printf("Pedestrian light: ");
                if (pedestrian_light == RED_LIGHT) {
                    printf("RED\n");
                } else {
                    printf("GREEN\n");
                }
                break;
        }

        if (cycle_count == light_cycle_time) {
            cycle_count = 0;
            switch (current_light) {
                case RED_LIGHT:
                    current_light = GREEN_LIGHT;
                    break;
                case YELLOW_LIGHT:
                    current_light = RED_LIGHT;
                    break;
                case GREEN_LIGHT:
                    current_light = YELLOW_LIGHT;
                    break;
            }
        }
        cycle_count++;

        if (pedestrian_cycle_count == pedestrian_cycle_time) {
            pedestrian_cycle_count = 0;
            switch (pedestrian_light) {
                case RED_LIGHT:
                    pedestrian_light = GREEN_LIGHT;
                    break;
                case YELLOW_LIGHT:
                    pedestrian_light = RED_LIGHT;
                    break;
                case GREEN_LIGHT:
                    pedestrian_light = YELLOW_LIGHT;
                    break;
            }
        }
        pedestrian_cycle_count++;

        current_time = localtime(&end_time);
        printf("Current time: %s\n", asctime(current_time));
        fflush(stdout);

        sleep(1);
    }

    return 0;
}