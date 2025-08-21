//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10 // in seconds
#define YELLOW_LIGHT_DURATION 5 // in seconds
#define GREEN_LIGHT_DURATION 15 // in seconds
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

// Function prototypes
void initialize_lights();
void update_lights();
void print_current_lights();

int main() {
    srand(time(NULL)); // Seed the random number generator with the current time

    initialize_lights();

    while (1) {
        update_lights();
        print_current_lights();
        sleep(TOTAL_CYCLE_DURATION);
    }

    return 0;
}

void initialize_lights() {
    int random_light = rand() % 3; // Generate a random number between 0 and 2

    switch (random_light) {
        case 0:
            printf("Initializing traffic light...\n");
            printf("Current light: Red\n");
            break;
        case 1:
            printf("Initializing traffic light...\n");
            printf("Current light: Yellow\n");
            break;
        case 2:
            printf("Initializing traffic light...\n");
            printf("Current light: Green\n");
            break;
    }
}

void update_lights() {
    int current_light = rand() % 3; // Generate a random number between 0 and 2

    switch (current_light) {
        case 0:
            printf("Updating traffic light...\n");
            printf("Current light: Red\n");
            break;
        case 1:
            printf("Updating traffic light...\n");
            printf("Current light: Yellow\n");
            break;
        case 2:
            printf("Updating traffic light...\n");
            printf("Current light: Green\n");
            break;
    }
}

void print_current_lights() {
    int current_light = rand() % 3; // Generate a random number between 0 and 2

    switch (current_light) {
        case 0:
            printf("Current light: Red\n");
            break;
        case 1:
            printf("Current light: Yellow\n");
            break;
        case 2:
            printf("Current light: Green\n");
            break;
    }
}