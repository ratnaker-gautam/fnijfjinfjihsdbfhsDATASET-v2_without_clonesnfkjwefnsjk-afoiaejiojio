//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Function to simulate traffic light
void traffic_light(int light) {
    // Initialize variables
    int i;
    int time = 1;
    int duration = 3;
    int current_light = RED_LIGHT;

    // Simulate traffic light
    while (1) {
        // Print current light
        printf("Current light: ");
        switch (current_light) {
            case RED_LIGHT:
                printf("RED\n");
                break;
            case YELLOW_LIGHT:
                printf("YELLOW\n");
                break;
            case GREEN_LIGHT:
                printf("GREEN\n");
                break;
        }

        // Simulate traffic light duration
        for (i = 0; i < duration; i++) {
            // Print traffic light duration
            printf("Duration: %d\n", i);
            sleep(time);
        }

        // Change traffic light
        current_light = (current_light + 1) % 3;
    }
}

int main() {
    // Simulate traffic light
    traffic_light(0);

    return 0;
}