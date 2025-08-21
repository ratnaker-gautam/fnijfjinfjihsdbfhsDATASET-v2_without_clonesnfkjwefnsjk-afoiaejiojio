//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: curious
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Declare variables
    int stepsTaken = 0;
    int caloriesBurned = 0;
    float distanceTraveled = 0.0f;

    // Create a loop to simulate walking
    while (1)
    {
        // Get the user's input
        int command = getchar();

        // Process the user's input
        switch (command)
        {
            case 'f': // Forward
                stepsTaken++;
                distanceTraveled += 0.1f;
                caloriesBurned += 20;
                break;
            case 'b': // Back
                stepsTaken--;
                distanceTraveled -= 0.1f;
                caloriesBurned -= 20;
                break;
            case 'l': // Left
                stepsTaken--;
                distanceTraveled -= 0.1f;
                caloriesBurned -= 10;
                break;
            case 'r': // Right
                stepsTaken++;
                distanceTraveled += 0.1f;
                caloriesBurned += 10;
                break;
            case 'q': // Quit
                exit(0);
                break;
            default:
                printf("Invalid command.\n");
                break;
        }

        // Display the user's progress
        printf("Steps taken: %d\n", stepsTaken);
        printf("Distance traveled: %.2f miles\n", distanceTraveled);
        printf("Calories burned: %d\n", caloriesBurned);
    }

    return 0;
}