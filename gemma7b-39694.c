//Gemma-7B DATASET v1.0 Category: Drone Remote Control ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CONTROLS 5

int main()
{
    // Define controls array
    char controls[MAX_CONTROLS] = {'a', 'b', 'c', 'd', 'e'};

    // Initialize controller
    char controller = controls[0];

    // Loop until user input changes controller
    while (controller == controls[0])
    {
        // Get user input
        char input = getchar();

        // Check if input matches a control
        for (int i = 0; i < MAX_CONTROLS; i++)
        {
            if (input == controls[i])
            {
                // Set controller to the selected control
                controller = controls[i];

                // Send command to drone
                switch (controller)
                {
                    case 'a':
                        printf("Command: Move forward\n");
                        break;
                    case 'b':
                        printf("Command: Move right\n");
                        break;
                    case 'c':
                        printf("Command: Move back\n");
                        break;
                    case 'd':
                        printf("Command: Move left\n");
                        break;
                    case 'e':
                        printf("Command: Stop\n");
                        break;
                }

                // Update controller
                controller = controls[0];
            }
        }
    }

    return 0;
}