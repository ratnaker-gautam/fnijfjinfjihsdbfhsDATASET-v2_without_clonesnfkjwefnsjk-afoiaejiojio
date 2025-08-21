//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Traffic light states
enum state {RED, YELLOW, GREEN};

// Traffic light colors
enum color {OFF, RED_COLOR, YELLOW_COLOR, GREEN_COLOR};

// Traffic light timings
int timings[] = {30, 5, 20};

// Current state and color
enum state current_state = RED;
enum color current_color = OFF;

// Function to change the traffic light state
void change_state()
{
    // Update the current state
    current_state = (current_state + 1) % 3;

    // Update the current color
    switch (current_state)
    {
        case RED: current_color = RED_COLOR; break;
        case YELLOW: current_color = YELLOW_COLOR; break;
        case GREEN: current_color = GREEN_COLOR; break;
    }
}

// Function to print the traffic light status
void print_status()
{
    printf("Traffic light status:\n");
    printf("State: %s\n", current_state == RED ? "RED" : current_state == YELLOW ? "YELLOW" : "GREEN");
    printf("Color: %s\n", current_color == OFF ? "OFF" : current_color == RED_COLOR ? "RED" : current_color == YELLOW_COLOR ? "YELLOW" : "GREEN");
}

// Main function
int main()
{
    // Welcome message
    printf("Welcome to the traffic light controller!\n");

    // Loop forever
    while (1)
    {
        // Print the current traffic light status
        print_status();

        // Wait for the current state to time out
        sleep(timings[current_state]);

        // Change the traffic light state
        change_state();
    }

    return 0;
}