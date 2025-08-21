//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

// Function to print the current state of the traffic light
void print_state(int state) {
    switch(state) {
        case RED:
            printf("Traffic light is RED\n");
            break;
        case YELLOW:
            printf("Traffic light is YELLOW\n");
            break;
        case GREEN:
            printf("Traffic light is GREEN\n");
            break;
        default:
            printf("Invalid state\n");
            break;
    }
}

// Function to change the state of the traffic light
void change_state(int* state) {
    int next_state;

    // Randomly choose the next state
    srand(time(NULL));
    next_state = rand() % 3;

    // Change the state
    *state = next_state;
}

// Main function
int main() {
    int state = RED;

    // Simulate the traffic light for 10 seconds
    for(int i = 0; i < 10; i++) {
        printf("Current state: ");
        print_state(state);
        change_state(&state);
        sleep(1);
    }

    return 0;
}