//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

int main() {
    // Traffic light states
    int state = RED;
    // Traffic light timer
    int timer = 0;

    // Main loop
    while (true) {
        // Display the current traffic light state
        switch (state) {
            case RED:
                printf("Red light is on\n");
                break;
            case YELLOW:
                printf("Yellow light is on\n");
                break;
            case GREEN:
                printf("Green light is on\n");
                break;
        }

        // Increment the timer
        timer++;

        // Update the traffic light state
        if (timer >= 10) {
            // Reset the timer
            timer = 0;

            // Switch to the next state
            switch (state) {
                case RED:
                    state = GREEN;
                    break;
                case YELLOW:
                    state = RED;
                    break;
                case GREEN:
                    state = YELLOW;
                    break;
            }
        }
    }

    return 0;
}