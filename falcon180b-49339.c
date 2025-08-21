//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define GREEN 1
#define YELLOW 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4

// Define the duration of each traffic light phase in seconds
#define RED_DURATION 30
#define GREEN_DURATION 30
#define YELLOW_DURATION 5
#define PEDESTRIAN_GREEN_DURATION 15
#define PEDESTRIAN_RED_DURATION 15

void traffic_light_controller() {
    int current_phase = RED;
    time_t start_time = time(NULL);

    while (current_phase!= RED) {
        time_t elapsed_time = difftime(time(NULL), start_time);

        switch (current_phase) {
            case RED:
                printf("Traffic light is red\n");
                if (elapsed_time >= RED_DURATION) {
                    current_phase = GREEN;
                }
                break;
            case GREEN:
                printf("Traffic light is green\n");
                if (elapsed_time >= GREEN_DURATION) {
                    current_phase = YELLOW;
                }
                break;
            case YELLOW:
                printf("Traffic light is yellow\n");
                if (elapsed_time >= YELLOW_DURATION) {
                    current_phase = RED;
                }
                break;
            case PEDESTRIAN_RED:
                printf("Pedestrian light is red\n");
                if (elapsed_time >= PEDESTRIAN_RED_DURATION) {
                    current_phase = PEDESTRIAN_GREEN;
                }
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian light is green\n");
                if (elapsed_time >= PEDESTRIAN_GREEN_DURATION) {
                    current_phase = PEDESTRIAN_RED;
                }
                break;
        }

        sleep(1);
    }
}

int main() {
    traffic_light_controller();
    return 0;
}