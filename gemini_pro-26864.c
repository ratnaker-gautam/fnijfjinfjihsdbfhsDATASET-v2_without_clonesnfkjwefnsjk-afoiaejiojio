//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Traffic light states
#define RED 0
#define GREEN 1
#define YELLOW 2

// Traffic light colors
#define RED_COLOR "\033[1;31mRED\033[0m"
#define GREEN_COLOR "\033[1;32mGREEN\033[0m"
#define YELLOW_COLOR "\033[1;33mYELLOW\033[0m"

// Traffic light display
void display_traffic_light(int state) {
    switch (state) {
        case RED:
            printf("         \n");
            printf("         \n");
            printf("    %s    \n", RED_COLOR);
            printf("         \n");
            printf("         \n");
            break;
        case GREEN:
            printf("         \n");
            printf("    %s    \n", GREEN_COLOR);
            printf("         \n");
            printf("         \n");
            printf("         \n");
            break;
        case YELLOW:
            printf("         \n");
            printf("         \n");
            printf("    %s    \n", YELLOW_COLOR);
            printf("         \n");
            printf("         \n");
            break;
    }
}

// Traffic light controller
void traffic_light_controller() {
    // Initialize the traffic light state to RED
    int state = RED;

    // Loop forever
    while (1) {
        // Display the traffic light
        display_traffic_light(state);

        // Wait for 1 second
        sleep(1);

        // Change the traffic light state
        switch (state) {
            case RED:
                state = GREEN;
                break;
            case GREEN:
                state = YELLOW;
                break;
            case YELLOW:
                state = RED;
                break;
        }
    }
}

// Main function
int main() {
    // Start the traffic light controller
    traffic_light_controller();

    return 0;
}