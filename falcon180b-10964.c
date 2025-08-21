//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the time for each light
#define RED_LIGHT_TIME 10
#define YELLOW_LIGHT_TIME 3
#define GREEN_LIGHT_TIME 20

// Define the states of the traffic light
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Define the state of the traffic light
int state = RED_LIGHT;

// Define the time left for the current light
int time_left;

// Define the function to change the state of the traffic light
void change_state() {
    if (state == RED_LIGHT) {
        state = YELLOW_LIGHT;
        time_left = YELLOW_LIGHT_TIME;
    } else if (state == YELLOW_LIGHT) {
        state = GREEN_LIGHT;
        time_left = GREEN_LIGHT_TIME;
    } else if (state == GREEN_LIGHT) {
        state = RED_LIGHT;
        time_left = RED_LIGHT_TIME;
    }
}

// Define the function to update the time left for the current light
void update_time() {
    if (state == RED_LIGHT) {
        printf("The traffic light is red. ");
    } else if (state == YELLOW_LIGHT) {
        printf("The traffic light is yellow. ");
    } else if (state == GREEN_LIGHT) {
        printf("The traffic light is green. ");
    }

    if (time_left > 0) {
        time_left--;
    } else {
        change_state();
    }
}

// Define the main function
int main() {
    srand(time(NULL));
    int random_time = rand() % 30 + 1;

    printf("The traffic light will change in %d seconds...\n", random_time);

    for (int i = 0; i < random_time; i++) {
        update_time();
        sleep(1);
    }

    return 0;
}