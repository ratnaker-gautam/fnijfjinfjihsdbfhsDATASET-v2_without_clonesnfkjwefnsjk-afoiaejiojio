//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state in seconds
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Define the total cycle duration in seconds
#define TOTAL_CYCLE_DURATION (RED_DURATION + YELLOW_DURATION + GREEN_DURATION)

// Define the initial state of the traffic light
int state = RED;

// Define the time elapsed since the start of the cycle in seconds
int elapsed_time = 0;

// Define the function to change the state of the traffic light
void change_state() {
    switch (state) {
        case RED:
            state = YELLOW;
            break;
        case YELLOW:
            state = GREEN;
            break;
        case GREEN:
            state = RED;
            break;
    }
    elapsed_time = 0;
}

// Define the function to update the state of the traffic light
void update_state() {
    elapsed_time++;
    if (elapsed_time >= TOTAL_CYCLE_DURATION) {
        change_state();
        elapsed_time = 0;
    }
}

// Define the main function
int main() {
    printf("Traffic light controller started\n");
    while (1) {
        printf("Current state: ");
        switch (state) {
            case RED:
                printf("RED\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
        }
        update_state();
        sleep(1);
    }
    return 0;
}