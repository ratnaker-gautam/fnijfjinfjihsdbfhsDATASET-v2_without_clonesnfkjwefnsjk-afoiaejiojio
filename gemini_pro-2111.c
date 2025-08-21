//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the states of the traffic light
enum state { RED, YELLOW, GREEN };

// Define the time (in seconds) that each state will last
int red_time = 5;
int yellow_time = 2;
int green_time = 5;

// Define the colors of the traffic light
char *red_color = "Red";
char *yellow_color = "Yellow";
char *green_color = "Green";

// Define the function that will control the traffic light
void control_traffic_light(void)
{
    // Initialize the state of the traffic light to RED
    enum state state = RED;

    // Loop forever, controlling the traffic light
    while (1)
    {
        // Print the current state of the traffic light
        printf("The traffic light is currently %s\n", state == RED ? red_color : state == YELLOW ? yellow_color : green_color);

        // Wait for the appropriate amount of time, depending on the current state
        switch (state)
        {
        case RED:
            sleep(red_time);
            break;
        case YELLOW:
            sleep(yellow_time);
            break;
        case GREEN:
            sleep(green_time);
            break;
        }

        // Change the state of the traffic light to the next state
        state = (state + 1) % 3;
    }
}

// Main function
int main(void)
{
    // Control the traffic light
    control_traffic_light();

    return 0;
}