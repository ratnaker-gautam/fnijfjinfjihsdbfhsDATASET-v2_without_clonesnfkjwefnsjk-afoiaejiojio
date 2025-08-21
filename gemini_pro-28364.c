//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>

// Traffic light states
#define RED 0
#define GREEN 1
#define YELLOW 2

// Traffic light timings (in seconds)
#define RED_TIME 30
#define GREEN_TIME 20
#define YELLOW_TIME 5

// Traffic light state
int state = RED;

// Current time
struct timeval now;

// Main function
int main() {
    // Initialize the traffic light
    state = RED;
    gettimeofday(&now, NULL);

    // Main loop
    while (1) {
        // Check the current time
        gettimeofday(&now, NULL);

        // Update the traffic light state
        switch (state) {
            case RED:
                if (now.tv_sec > now.tv_sec + RED_TIME) {
                    state = GREEN;
                    gettimeofday(&now, NULL);
                }
                break;
            case GREEN:
                if (now.tv_sec > now.tv_sec + GREEN_TIME) {
                    state = YELLOW;
                    gettimeofday(&now, NULL);
                }
                break;
            case YELLOW:
                if (now.tv_sec > now.tv_sec + YELLOW_TIME) {
                    state = RED;
                    gettimeofday(&now, NULL);
                }
                break;
        }

        // Print the traffic light state
        switch (state) {
            case RED:
                printf("RED\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
        }

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}