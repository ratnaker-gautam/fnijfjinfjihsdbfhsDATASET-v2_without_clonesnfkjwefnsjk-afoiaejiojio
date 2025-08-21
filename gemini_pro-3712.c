//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the states of the traffic light
#define RED 0
#define YELLOW 1
#define GREEN 2

// Function to generate a random number between two values
int random_range(int min, int max)
{
    return rand() % (max - min + 1) + min;
}

// Function to simulate the traffic light controller
void traffic_light_controller()
{
    // Initialize the current state of the traffic light
    int current_state = RED;

    // Initialize the time remaining in the current state
    int time_remaining = random_range(5, 10);

    // Loop until the user presses the 'q' key
    while (getchar() != 'q')
    {
        // Decrement the time remaining in the current state
        time_remaining--;

        // Check if the time remaining in the current state has expired
        if (time_remaining <= 0)
        {
            // Advance to the next state
            current_state = (current_state + 1) % 3;

            // Reset the time remaining in the current state
            time_remaining = random_range(5, 10);
        }

        // Print the current state of the traffic light
        switch (current_state)
        {
        case RED:
            printf("The traffic light is RED.\n");
            break;
        case YELLOW:
            printf("The traffic light is YELLOW.\n");
            break;
        case GREEN:
            printf("The traffic light is GREEN.\n");
            break;
        }
    }
}

int main()
{
    // Initialize the random number generator
    srand(time(NULL));

    // Simulate the traffic light controller
    traffic_light_controller();

    return 0;
}