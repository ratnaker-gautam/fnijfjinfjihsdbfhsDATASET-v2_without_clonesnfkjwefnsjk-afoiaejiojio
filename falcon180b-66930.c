//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <signal.h>

// Define the signal number for the timer
#define SIGALRM 14

// Define the duration of each light in seconds
#define RED_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 30

// Define the state of the traffic light
typedef enum {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
} TrafficLightState;

// Define the function prototypes
void setup_signals(void);
void change_light(TrafficLightState new_state);
void red_light(int duration);
void yellow_light(int duration);
void green_light(int duration);

// Define the global variables
TrafficLightState current_state = RED_LIGHT;
int light_duration = RED_LIGHT_DURATION;

// Define the main function
int main() {
    setup_signals();

    // Start with the red light
    red_light(light_duration);

    return 0;
}

// Define the setup_signals function
void setup_signals(void) {
    signal(SIGALRM, change_light);
}

// Define the change_light function
void change_light(TrafficLightState new_state) {
    current_state = new_state;
    light_duration = (current_state == RED_LIGHT)? RED_LIGHT_DURATION : GREEN_LIGHT_DURATION;
}

// Define the red_light function
void red_light(int duration) {
    printf("Red light for %d seconds\n", duration);
    sleep(duration);
    change_light(YELLOW_LIGHT);
}

// Define the yellow_light function
void yellow_light(int duration) {
    printf("Yellow light for %d seconds\n", duration);
    sleep(duration);
    change_light(GREEN_LIGHT);
}

// Define the green_light function
void green_light(int duration) {
    printf("Green light for %d seconds\n", duration);
    sleep(duration);
    change_light(RED_LIGHT);
}