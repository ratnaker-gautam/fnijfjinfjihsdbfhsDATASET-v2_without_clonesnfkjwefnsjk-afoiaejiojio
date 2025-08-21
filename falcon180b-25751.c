//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define LIGHT_CHANGE_DELAY 5

// Function to print the current light status
void print_light_status(int current_light) {
    switch (current_light) {
        case RED_LIGHT:
            printf("Red light is on\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light is on\n");
            break;
        case GREEN_LIGHT:
            printf("Green light is on\n");
            break;
        default:
            printf("Invalid light status\n");
            break;
    }
}

// Function to change the light after a delay
void change_light(int* current_light) {
    int next_light;

    if (*current_light == RED_LIGHT) {
        next_light = YELLOW_LIGHT;
    } else if (*current_light == YELLOW_LIGHT) {
        next_light = GREEN_LIGHT;
    } else {
        next_light = RED_LIGHT;
    }

    printf("Changing light from %d to %d in %d seconds\n", *current_light, next_light, LIGHT_CHANGE_DELAY);
    sleep(LIGHT_CHANGE_DELAY);
    *current_light = next_light;
    print_light_status(*current_light);
}

// Main function to simulate the traffic light controller
int main() {
    int current_light = RED_LIGHT;

    while (1) {
        change_light(&current_light);
    }

    return 0;
}