//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 10 // in seconds
#define YELLOW_LIGHT_DURATION 3 // in seconds
#define GREEN_LIGHT_DURATION 7 // in seconds

void traffic_light_controller(int intersection_id) {
    int current_light = RED_LIGHT; // start with red light
    time_t start_time = time(NULL); // get the current time

    while (1) {
        switch (current_light) {
            case RED_LIGHT: // red light
                printf("Intersection %d: Red light is on\n", intersection_id);
                fflush(stdout);
                if (difftime(time(NULL), start_time) >= RED_LIGHT_DURATION) { // time for red light is over
                    current_light = GREEN_LIGHT; // switch to green light
                    start_time = time(NULL); // reset the start time
                }
                break;
            case YELLOW_LIGHT: // yellow light
                printf("Intersection %d: Yellow light is on\n", intersection_id);
                fflush(stdout);
                if (difftime(time(NULL), start_time) >= YELLOW_LIGHT_DURATION) { // time for yellow light is over
                    current_light = RED_LIGHT; // switch to red light
                    start_time = time(NULL); // reset the start time
                }
                break;
            case GREEN_LIGHT: // green light
                printf("Intersection %d: Green light is on\n", intersection_id);
                fflush(stdout);
                if (difftime(time(NULL), start_time) >= GREEN_LIGHT_DURATION) { // time for green light is over
                    current_light = YELLOW_LIGHT; // switch to yellow light
                    start_time = time(NULL); // reset the start time
                }
                break;
        }
        sleep(1); // wait for 1 second
    }
}

int main(int argc, char *argv[]) {
    int intersection_id = 1; // set the intersection ID

    printf("Traffic light controller for intersection %d\n", intersection_id);
    traffic_light_controller(intersection_id);

    return 0;
}