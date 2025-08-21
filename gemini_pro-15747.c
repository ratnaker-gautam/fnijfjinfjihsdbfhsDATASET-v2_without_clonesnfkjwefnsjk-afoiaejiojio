//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

int main()
{
    // Initialize random number generator
    srand((unsigned int)time(NULL));

    // Define states
    enum State { RED, YELLOW, GREEN };

    // Define state transitions
    enum Transition { RED_TO_YELLOW, YELLOW_TO_GREEN, GREEN_TO_RED };

    // Define probabilities
    double probabilities[3] = {0.3, 0.5, 0.2};

    // Set initial state
    enum State state = RED;

    // Loop indefinitely
    while (1)
    {
        // Print current state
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
        }

        // Generate random number
        double random = ((double)rand()) / ((double)RAND_MAX);

        // Compute cumulative probabilities
        double cumulative_probabilities[3] = {probabilities[0],
                                                probabilities[0] + probabilities[1],
                                                probabilities[0] + probabilities[1] + probabilities[2]};

        // Determine next state
        enum Transition transition;
        for (transition = RED_TO_YELLOW; transition < GREEN_TO_RED; transition++)
        {
            if (random <= cumulative_probabilities[transition])
            {
                break;
            }
        }

        // Update state
        switch (transition)
        {
        case RED_TO_YELLOW:
            state = YELLOW;
            break;
        case YELLOW_TO_GREEN:
            state = GREEN;
            break;
        case GREEN_TO_RED:
            state = RED;
            break;
        }

        // Wait for a random amount of time
        sleep((rand() % 10) + 1);
    }

    return EXIT_SUCCESS;
}