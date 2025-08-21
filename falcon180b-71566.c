//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN 3
#define NUM_STATES 4

#define LIGHT_DELAY 3 // in seconds

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN;
    time_t start_time;

    srand(time(NULL));
    start_time = time(NULL);

    while (1) {
        switch (state) {
            case RED:
                printf("The traffic light is red.\n");
                fflush(stdout);
                if (pedestrian_state == PEDESTRIAN) {
                    printf("Pedestrians can cross.\n");
                } else {
                    printf("No pedestrians allowed.\n");
                }
                state = YELLOW;
                break;
            case YELLOW:
                printf("The traffic light is yellow.\n");
                fflush(stdout);
                if (pedestrian_state == PEDESTRIAN) {
                    printf("Pedestrians can cross.\n");
                } else {
                    printf("No pedestrians allowed.\n");
                }
                state = GREEN;
                break;
            case GREEN:
                printf("The traffic light is green.\n");
                fflush(stdout);
                if (pedestrian_state == PEDESTRIAN) {
                    printf("No pedestrians allowed.\n");
                } else {
                    printf("Pedestrians can cross.\n");
                }
                state = RED;
                break;
            case PEDESTRIAN:
                printf("The traffic light is for pedestrians.\n");
                fflush(stdout);
                if (state == RED) {
                    printf("Pedestrians can cross.\n");
                } else {
                    printf("No pedestrians allowed.\n");
                }
                pedestrian_state = (pedestrian_state + 1) % NUM_STATES;
                break;
        }

        time_t current_time = time(NULL);
        int elapsed_seconds = difftime(current_time, start_time);

        if (elapsed_seconds >= LIGHT_DELAY) {
            start_time = current_time;
            state = (state + 1) % NUM_STATES;
        }

        usleep(1000000); // sleep for 1 second
    }

    return 0;
}