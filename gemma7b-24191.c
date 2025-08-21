//Gemma-7B DATASET v1.0 Category: Traffic Light Controller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Traffic Light Controller

    // Define the traffic light colors
    #define RED 0
    #define YELLOW 1
    #define GREEN 2

    // Initialize the traffic light status
    int current_status = RED;

    // Set the timer for the next state
    int timer = 0;

    // Loop until the traffic light changes state
    while(1)
    {
        // Display the current traffic light status
        switch(current_status)
        {
            case RED:
                printf("Red\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
        }

        // Increment the timer
        timer++;

        // If the timer reaches the next state, change the state
        if(timer == 5)
        {
            current_status = (current_status + 1) % 3;

            // Reset the timer
            timer = 0;
        }

        // Sleep for a while
        sleep(1);
    }

    return 0;
}