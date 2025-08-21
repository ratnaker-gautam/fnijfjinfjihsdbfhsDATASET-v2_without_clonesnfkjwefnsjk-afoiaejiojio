//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the duration of each state (in seconds)
#define RED_DURATION 30
#define YELLOW_DURATION 5
#define GREEN_DURATION 45

// Define the GPIO pins that the traffic light is connected to
#define RED_PIN     17
#define YELLOW_PIN  27
#define GREEN_PIN   22

// Set up the GPIO pins
void setup_gpio()
{
    // Export the GPIO pins
    system("echo 17 > /sys/class/gpio/export");
    system("echo 27 > /sys/class/gpio/export");
    system("echo 22 > /sys/class/gpio/export");

    // Set the GPIO pins to output mode
    system("echo out > /sys/class/gpio/gpio17/direction");
    system("echo out > /sys/class/gpio/gpio27/direction");
    system("echo out > /sys/class/gpio/gpio22/direction");

    // Set the initial state of the traffic light to red
    system("echo 0 > /sys/class/gpio/gpio17/value");
    system("echo 0 > /sys/class/gpio/gpio27/value");
    system("echo 0 > /sys/class/gpio/gpio22/value");
}

// Change the state of the traffic light
void change_state(int state)
{
    switch (state) {
        case RED:
            system("echo 1 > /sys/class/gpio/gpio17/value");
            system("echo 0 > /sys/class/gpio/gpio27/value");
            system("echo 0 > /sys/class/gpio/gpio22/value");
            break;
        case YELLOW:
            system("echo 0 > /sys/class/gpio/gpio17/value");
            system("echo 1 > /sys/class/gpio/gpio27/value");
            system("echo 0 > /sys/class/gpio/gpio22/value");
            break;
        case GREEN:
            system("echo 0 > /sys/class/gpio/gpio17/value");
            system("echo 0 > /sys/class/gpio/gpio27/value");
            system("echo 1 > /sys/class/gpio/gpio22/value");
            break;
    }
}

// Run the traffic light controller
void run_traffic_light_controller()
{
    // Keep track of the current state of the traffic light
    int state = RED;

    // Loop forever, changing the state of the traffic light as needed
    while (1) {
        // Check if it is time to change the state of the traffic light
        switch (state) {
            case RED:
                if (time(NULL) >= RED_DURATION) {
                    state = YELLOW;
                }
                break;
            case YELLOW:
                if (time(NULL) >= RED_DURATION + YELLOW_DURATION) {
                    state = GREEN;
                }
                break;
            case GREEN:
                if (time(NULL) >= RED_DURATION + YELLOW_DURATION + GREEN_DURATION) {
                    state = RED;
                }
                break;
        }

        // Change the state of the traffic light
        change_state(state);

        // Sleep for 1 second
        sleep(1);
    }
}

// Main function
int main()
{
    // Set up the GPIO pins
    setup_gpio();

    // Run the traffic light controller
    run_traffic_light_controller();

    return 0;
}