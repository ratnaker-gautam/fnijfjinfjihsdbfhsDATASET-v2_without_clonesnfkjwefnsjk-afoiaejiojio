//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN 1
#define YELLOW 2
#define RED 3

// Function prototypes
void init();
void change_light();
void run_simulation();

int main() {
    init();
    run_simulation();
    return 0;
}

// Initializes the traffic light system
void init() {
    printf("Initializing traffic light system...\n");
    srand(time(NULL)); // Seed the random number generator with the current time
}

// Changes the current traffic light state
void change_light() {
    int new_state = rand() % 3; // Generate a random number between 0 and 2
    printf("Changing traffic light state to %d...\n", new_state);
    switch (new_state) {
        case GREEN:
            printf("Traffic light is now green.\n");
            break;
        case YELLOW:
            printf("Traffic light is now yellow.\n");
            break;
        case RED:
            printf("Traffic light is now red.\n");
            break;
    }
}

// Runs the traffic light simulation
void run_simulation() {
    int current_state = GREEN; // Start with the traffic light in the green state
    while (1) {
        printf("Current traffic light state: %d\n", current_state);
        if (current_state == GREEN) {
            printf("Pedestrians can cross.\n");
        } else if (current_state == YELLOW) {
            printf("Pedestrians should not cross.\n");
        } else if (current_state == RED) {
            printf("Vehicles can pass.\n");
        }
        change_light(); // Change the traffic light state
        if (current_state == GREEN) {
            printf("Vehicles must stop.\n");
        } else if (current_state == YELLOW) {
            printf("Vehicles should slow down.\n");
        } else if (current_state == RED) {
            printf("Pedestrians can cross.\n");
        }
        usleep(1000000); // Pause for 1 second
    }
}