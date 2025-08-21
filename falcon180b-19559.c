//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define LIGHT_CHANGE_DELAY 5 // In seconds

void change_light(int* current_light, int* next_light) {
    *next_light = (*current_light + 1) % 4; // Increment light and wrap around if necessary
}

int main() {
    srand(time(NULL)); // Seed random number generator

    int current_light = rand() % 4; // Start with a random light
    int next_light = rand() % 4; // Pre-determine the next light

    while (1) {
        system("clear"); // Clear the console

        printf("Current light: ");
        if (current_light == RED_LIGHT) {
            printf("Red\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("Yellow\n");
        } else if (current_light == GREEN_LIGHT) {
            printf("Green\n");
        } else if (current_light == PEDESTRIAN_LIGHT) {
            printf("Pedestrian\n");
        }

        printf("Next light in %d seconds: ", LIGHT_CHANGE_DELAY);
        if (next_light == RED_LIGHT) {
            printf("Red\n");
        } else if (next_light == YELLOW_LIGHT) {
            printf("Yellow\n");
        } else if (next_light == GREEN_LIGHT) {
            printf("Green\n");
        } else if (next_light == PEDESTRIAN_LIGHT) {
            printf("Pedestrian\n");
        }

        sleep(LIGHT_CHANGE_DELAY); // Pause for the specified delay

        change_light(&current_light, &next_light); // Update the lights
    }

    return 0;
}