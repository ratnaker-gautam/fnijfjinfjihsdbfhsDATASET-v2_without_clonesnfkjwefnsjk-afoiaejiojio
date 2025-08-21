//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state in seconds
#define RED_DURATION 30
#define YELLOW_DURATION 5
#define GREEN_DURATION 45

// Define the GPIO pins for the traffic light LEDs
#define RED_LED 17
#define YELLOW_LED 18
#define GREEN_LED 27

// Define the GPIO pin for the pedestrian button
#define PEDESTRIAN_BUTTON 22

// Set up the GPIO pins
void setup_gpio() {
    // Set the GPIO pins for the traffic light LEDs to output mode
    system("gpio mode 17 out");
    system("gpio mode 18 out");
    system("gpio mode 27 out");

    // Set the GPIO pin for the pedestrian button to input mode
    system("gpio mode 22 in");
}

// Turn on the specified LED
void turn_on_led(int led) {
    char command[50];
    sprintf(command, "gpio write %d 1", led);
    system(command);
}

// Turn off the specified LED
void turn_off_led(int led) {
    char command[50];
    sprintf(command, "gpio write %d 0", led);
    system(command);
}

// Run the traffic light controller
void run_traffic_light() {
    // Initialize the state of the traffic light to RED
    int state = RED;

    // Initialize the time remaining in the current state to the duration of the state
    int time_remaining = RED_DURATION;

    // Loop forever
    while (1) {
        // Decrement the time remaining in the current state
        time_remaining--;

        // If the time remaining in the current state is 0, advance to the next state
        if (time_remaining == 0) {
            switch (state) {
                case RED:
                    state = GREEN;
                    time_remaining = GREEN_DURATION;
                    break;
                case GREEN:
                    state = YELLOW;
                    time_remaining = YELLOW_DURATION;
                    break;
                case YELLOW:
                    state = RED;
                    time_remaining = RED_DURATION;
                    break;
            }
        }

        // Turn on the LED for the current state
        switch (state) {
            case RED:
                turn_on_led(RED_LED);
                turn_off_led(YELLOW_LED);
                turn_off_led(GREEN_LED);
                break;
            case YELLOW:
                turn_off_led(RED_LED);
                turn_on_led(YELLOW_LED);
                turn_off_led(GREEN_LED);
                break;
            case GREEN:
                turn_off_led(RED_LED);
                turn_off_led(YELLOW_LED);
                turn_on_led(GREEN_LED);
                break;
        }

        // Check if the pedestrian button has been pressed
        int button_state = system("gpio read 22");
        if (button_state == 0) {
            // The pedestrian button has been pressed, so give the pedestrian a green light
            state = GREEN;
            time_remaining = GREEN_DURATION;
        }

        // Sleep for 1 second
        sleep(1);
    }
}

// Main function
int main() {
    // Set up the GPIO pins
    setup_gpio();

    // Run the traffic light controller
    run_traffic_light();

    return 0;
}