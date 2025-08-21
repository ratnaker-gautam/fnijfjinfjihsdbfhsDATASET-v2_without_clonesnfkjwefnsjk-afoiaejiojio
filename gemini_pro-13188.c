//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

// Constants
#define RED_LIGHT_DURATION 3
#define YELLOW_LIGHT_DURATION 1
#define GREEN_LIGHT_DURATION 5

// Function prototypes
void traffic_light_controller(void);
void delay(unsigned int seconds);

// Main function
int main(void)
{
    // Call the traffic light controller function
    traffic_light_controller();

    return 0;
}

// Function to control the traffic light
void traffic_light_controller(void)
{
    // Initialize the traffic light state
    bool red_light_on = true;
    bool yellow_light_on = false;
    bool green_light_on = false;

    // Continuously loop to control the traffic light
    while (true)
    {
        // If the red light is on, turn it off and turn on the yellow light
        if (red_light_on)
        {
            printf("Red light off\n");
            red_light_on = false;
            yellow_light_on = true;

            // Delay for the yellow light duration
            delay(YELLOW_LIGHT_DURATION);
        }

        // If the yellow light is on, turn it off and turn on the green light
        if (yellow_light_on)
        {
            printf("Yellow light off\n");
            yellow_light_on = false;
            green_light_on = true;

            // Delay for the green light duration
            delay(GREEN_LIGHT_DURATION);
        }

        // If the green light is on, turn it off and turn on the red light
        if (green_light_on)
        {
            printf("Green light off\n");
            green_light_on = false;
            red_light_on = true;

            // Delay for the red light duration
            delay(RED_LIGHT_DURATION);
        }
    }
}

// Function to delay for a specified number of seconds
void delay(unsigned int seconds)
{
    sleep(seconds);
}