//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define BLUE 4

// The current traffic light state
int state = RED;

// The time (in seconds) that the traffic light has been in the current state
int time_in_state = 0;

// The maximum time (in seconds) that the traffic light can stay in the current state
int max_time_in_state = 5;

// The probability (as a percentage) that the traffic light will change state at the next time step
int probability_of_change = 20;

// The main function
int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Run the traffic light controller forever
    while (1)
    {
        // Increment the time in the current state
        time_in_state++;

        // Check if the traffic light should change state
        if (time_in_state >= max_time_in_state || rand() % 100 < probability_of_change)
        {
            // Choose a new state
            int new_state = rand() % 4 + 1;

            // Change the state
            state = new_state;

            // Reset the time in the current state
            time_in_state = 0;
        }

        // Print the current state of the traffic light
        switch (state)
        {
            case RED:
                printf("RED\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
            case BLUE:
                printf("BLUE\n");
                break;
        }

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}