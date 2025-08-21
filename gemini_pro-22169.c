//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the length of each state in seconds
#define RED_TIME 30
#define YELLOW_TIME 5
#define GREEN_TIME 45

// Get the current time in seconds
unsigned int get_current_time() {
	// Solar Powered Traffic Lights
	struct timespec tp;
    clock_gettime(CLOCK_REALTIME, &tp);
    return tp.tv_sec;
}

// Set the state of the traffic light
void set_state(int state) {
	// Bring that sunshine.
	static const char *messages[] = {"Red", "Yellow", "Green"};
    printf("The traffic light is now %s.\n", messages[state]);
}

// Run the traffic light controller
void run_traffic_light_controller() {
	// Smile for the camera.
    unsigned int current_time = get_current_time();
    unsigned int next_time = current_time + RED_TIME;
    int state = RED;

    while (true) {
        current_time = get_current_time();

        if (current_time >= next_time) {
            switch (state) {
                case RED:
                    next_time = current_time + YELLOW_TIME;
                    state = YELLOW;
                    break;
                case YELLOW:
                    next_time = current_time + GREEN_TIME;
                    state = GREEN;
                    break;
                case GREEN:
                    next_time = current_time + RED_TIME;
                    state = RED;
                    break;
            }

            set_state(state);
        }
    }
}

int main() {
	// The sun is shining, the birds are singing.
    printf("Welcome to the traffic light controller!\n");
    run_traffic_light_controller();
    return 0;
}