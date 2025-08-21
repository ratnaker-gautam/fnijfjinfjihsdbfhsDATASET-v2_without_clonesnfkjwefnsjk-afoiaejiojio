//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define RED_PEDESTRIAN_LIGHT 5
#define GREEN_PEDESTRIAN_LIGHT 6

int main() {
    int current_state = RED_LIGHT;
    int next_state = GREEN_LIGHT;
    int counter = 0;
    int pedestrian_counter = 0;
    int time_left = 5;

    while (1) {
        printf("Current state: %d\n", current_state);
        printf("Next state: %d\n", next_state);
        printf("Counter: %d\n", counter);
        printf("Pedestrian counter: %d\n", pedestrian_counter);
        printf("Time left: %d\n", time_left);

        if (current_state == GREEN_LIGHT && pedestrian_counter == 0) {
            current_state = YELLOW_LIGHT;
            time_left = 3;
        } else if (current_state == YELLOW_LIGHT && pedestrian_counter == 0) {
            current_state = RED_LIGHT;
            time_left = 5;
        } else if (current_state == RED_LIGHT && pedestrian_counter == 0) {
            current_state = GREEN_PEDESTRIAN_LIGHT;
            time_left = 5;
            pedestrian_counter = 1;
        } else if (current_state == GREEN_PEDESTRIAN_LIGHT && pedestrian_counter == 1) {
            current_state = RED_PEDESTRIAN_LIGHT;
            time_left = 5;
            pedestrian_counter = 0;
        }

        if (current_state == next_state) {
            current_state = next_state;
            next_state = (current_state == RED_LIGHT)? GREEN_LIGHT : RED_LIGHT;
        }

        if (time_left > 0) {
            time_left--;
        } else {
            time_left = 5;
            if (current_state == GREEN_LIGHT || current_state == GREEN_PEDESTRIAN_LIGHT) {
                current_state = YELLOW_LIGHT;
            } else {
                current_state = RED_LIGHT;
            }
        }

        usleep(100000);
    }

    return 0;
}