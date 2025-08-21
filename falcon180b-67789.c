//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Traffic Light States
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Time for each light in seconds
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 15

void traffic_light_controller(int* current_light, int* elapsed_time) {
    int next_light;

    // Check if the light should change
    if (*elapsed_time >= (*current_light == RED_LIGHT? RED_TIME : (*current_light == YELLOW_LIGHT? YELLOW_TIME : GREEN_TIME))) {
        // Change to the next light
        next_light = (RED_LIGHT + 1) % 3;

        // Reset the elapsed time
        *elapsed_time = 0;

        // Change the light
        *current_light = next_light;

        // Print the new light
        printf("The light has changed to %s\n", (*current_light == RED_LIGHT? "Red" : (*current_light == YELLOW_LIGHT? "Yellow" : "Green")));
    } else {
        // Increase the elapsed time
        *elapsed_time += 1;
    }
}

int main() {
    int current_light = RED_LIGHT;
    int elapsed_time = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Start the traffic light controller
    while (1) {
        traffic_light_controller(&current_light, &elapsed_time);

        // Wait for the next second
        sleep(1);
    }

    return 0;
}