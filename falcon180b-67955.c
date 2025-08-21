//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void initialize();
void change_light(int light_state);
void red_light(int duration);
void yellow_light(int duration);
void green_light(int duration);

int main() {
    int light_state = 0; // 0 = red light, 1 = yellow light, 2 = green light
    int duration = 5; // Duration of each light state in seconds

    srand(time(NULL)); // Seed the random number generator with the current time

    initialize(); // Call the initialize function to set up the traffic light

    while (1) {
        change_light(light_state); // Call the change_light function to change the light state
        duration = rand() % 10 + 5; // Generate a random duration between 5 and 14 seconds
        printf("The light will change in %d seconds.\n", duration);
        sleep(duration); // Pause for the duration of the light state
    }

    return 0;
}

void initialize() {
    printf("Initializing traffic light...\n");
    printf("Light is currently red.\n");
}

void change_light(int light_state) {
    switch (light_state) {
        case 0:
            printf("Light is now red.\n");
            red_light(5); // Change to red light for 5 seconds
            break;
        case 1:
            printf("Light is now yellow.\n");
            yellow_light(5); // Change to yellow light for 5 seconds
            break;
        case 2:
            printf("Light is now green.\n");
            green_light(10); // Change to green light for 10 seconds
            break;
        default:
            printf("Invalid light state.\n");
            break;
    }
}

void red_light(int duration) {
    printf("Light is red for %d seconds.\n", duration);
}

void yellow_light(int duration) {
    printf("Light is yellow for %d seconds.\n", duration);
}

void green_light(int duration) {
    printf("Light is green for %d seconds.\n", duration);
}