//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Define the traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the traffic light timings
#define RED_TIME 10
#define YELLOW_TIME 2
#define GREEN_TIME 15

// Define the traffic light colors
#define RED_COLOR "\033[31m"
#define YELLOW_COLOR "\033[33m"
#define GREEN_COLOR "\033[32m"
#define RESET_COLOR "\033[0m"

// Define the traffic light symbols
#define RED_SYMBOL "🟥"
#define YELLOW_SYMBOL "🟨"
#define GREEN_SYMBOL "🟩"

// Define the traffic light states
const char *STATE_NAMES[] = {
    "Red",
    "Yellow",
    "Green"
};

// Get a random time delay
int get_time_delay() {
    return (rand() % 1000) + 1;
}

// Display the traffic light status
void display_status(int state) {
    printf("%s%s: %s%s\n", RESET_COLOR, STATE_NAMES[state], (state == RED ? RED_SYMBOL : (state == YELLOW ? YELLOW_SYMBOL : GREEN_SYMBOL)), RESET_COLOR);
}

// Run the traffic light controller
void run_traffic_light_controller() {
    srand(time(NULL));
    int state = RED;
    while (1) {
        // Display the traffic light status
        display_status(state);

        // Get the current time
        time_t current_time = time(NULL);

        // Update the traffic light state
        switch (state) {
            case RED:
                if (current_time % RED_TIME == 0) { state = YELLOW;
                }
                break;
            case YELLOW:
                if (current_time % YELLOW_TIME == 0) { state = GREEN;
                }
                break;
            case GREEN:
                if (current_time % GREEN_TIME == 0) { state = RED;
                }
                break;
        }

        // Sleep for a random time delay
        int time_delay = get_time_delay();
        sleep(time_delay);
    }
}

int main() {
    // Run the traffic light controller
    run_traffic_light_controller();

    return 0;
}