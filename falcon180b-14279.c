//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 4
#define LIGHT_DURATION 10 // in seconds

// Function prototypes
void initialize_lights();
void start_lights();
void stop_lights();

int main() {
    srand(time(NULL)); // Seed the random number generator
    initialize_lights();
    start_lights();

    return 0;
}

void initialize_lights() {
    int i;
    for (i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d is currently off.\n", i+1);
    }
}

void start_lights() {
    int i, current_light = rand() % NUM_LIGHTS; // Start at a random light
    printf("Starting traffic lights at light %d.\n", current_light+1);
    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Light %d is red.\n", current_light+1);
                break;
            case YELLOW_LIGHT:
                printf("Light %d is yellow.\n", current_light+1);
                break;
            case GREEN_LIGHT:
                printf("Light %d is green.\n", current_light+1);
                break;
            case PEDESTRIAN_LIGHT:
                printf("Light %d is for pedestrians.\n", current_light+1);
                break;
        }
        sleep(LIGHT_DURATION); // Wait for the light to change
        current_light = (current_light + 1) % NUM_LIGHTS; // Move to the next light
    }
}

void stop_lights() {
    printf("Stopping traffic lights.\n");
}