//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

int main() {
    // Initialize traffic light states
    int state = RED;
    int time = 0;

    // Main loop
    while (1) {
        // Update traffic light state
        switch (state) {
            case RED:
                if (time >= 60) {
                    state = GREEN;
                    time = 0;
                }
                break;
            case YELLOW:
                if (time >= 5) {
                    state = RED;
                    time = 0;
                }
                break;
            case GREEN:
                if (time >= 90) {
                    state = YELLOW;
                    time = 0;
                }
                break;
        }

        // Print traffic light state
        switch (state) {
            case RED:
                printf("RED\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
        }

        // Increment time
        time++;
    }

    return 0;
}