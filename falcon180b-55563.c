//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

void surrealist_traffic_light_controller(int duration) {
    // Initialize the traffic light state
    int state = RED_LIGHT;
    time_t start_time = time(NULL);

    // Loop until the specified duration has passed
    while (difftime(time(NULL), start_time) < duration) {
        // Print the current state of the traffic light
        switch (state) {
            case RED_LIGHT:
                printf("The traffic light is a deep shade of red, like the blood of a surreal dream.\n");
                break;
            case YELLOW_LIGHT:
                printf("The traffic light glows with a sickly yellow hue, like the eyes of a madman.\n");
                break;
            case GREEN_LIGHT:
                printf("The traffic light shines with a vibrant green light, like the emerald city of Oz.\n");
                break;
        }

        // Transition to the next state
        switch (state) {
            case RED_LIGHT:
                state = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                state = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                state = RED_LIGHT;
                break;
        }

        // Pause for a moment before continuing the loop
        sleep(1);
    }
}

int main() {
    // Run the surrealist traffic light controller for 60 seconds
    surrealist_traffic_light_controller(60);

    return 0;
}