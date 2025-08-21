//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

#define RED 0
#define YELLOW 1
#define GREEN 2

#define MAX_ROAD 4
#define MAX_STATE 3

#define SLEEP_TIME 1

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create traffic light controller
    int traffic_light_controller[MAX_ROAD][MAX_STATE];
    for (int i = 0; i < MAX_ROAD; i++) {
        for (int j = 0; j < MAX_STATE; j++) {
            traffic_light_controller[i][j] = RED;
        }
    }

    // Main loop
    while (1) {
        // Update traffic light controller
        for (int i = 0; i < MAX_ROAD; i++) {
            // Get current state
            int state = traffic_light_controller[i][0];

            // Change state
            switch (state) {
                case RED:
                    traffic_light_controller[i][0] = GREEN;
                    traffic_light_controller[i][1] = YELLOW;
                    traffic_light_controller[i][2] = RED;
                    break;
                case YELLOW:
                    traffic_light_controller[i][0] = RED;
                    traffic_light_controller[i][1] = RED;
                    traffic_light_controller[i][2] = YELLOW;
                    break;
                case GREEN:
                    traffic_light_controller[i][0] = YELLOW;
                    traffic_light_controller[i][1] = RED;
                    traffic_light_controller[i][2] = GREEN;
                    break;
            }
        }

        // Print traffic light controller
        for (int i = 0; i < MAX_ROAD; i++) {
            for (int j = 0; j < MAX_STATE; j++) {
                switch (traffic_light_controller[i][j]) {
                    case RED:
                        printf(" R ");
                        break;
                    case YELLOW:
                        printf(" Y ");
                        break;
                    case GREEN:
                        printf(" G ");
                        break;
                }
            }
            printf("\n");
        }

        // Sleep
        sleep(SLEEP_TIME);
    }

    return 0;
}