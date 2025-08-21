//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSENGERS 5
#define MAX_FLOORS 20

int main()
{
    int elevator[MAX_FLOORS], currentFloor = 0, numPassengers = 0;
    char command[20], floor[20];
    char passengerName[20][20];

    // Initialize the elevator and set it to floor 0
    for (int i = 0; i < MAX_FLOORS; i++)
        elevator[i] = 0;
    elevator[0] = 1;

    while (1)
    {
        // Get input from user
        printf("Enter command (up/down/status/quit): ");
        scanf("%s", command);

        switch (command[0])
        {
            case 'u':
                // Go up
                while (currentFloor < MAX_FLOORS && elevator[currentFloor] < MAX_PASSENGERS)
                {
                    elevator[currentFloor]++;
                    currentFloor++;
                }
                printf("Elevator is on floor %d.\n", currentFloor);
                break;

            case 'd':
                // Go down
                while (currentFloor > 0 && elevator[currentFloor] > 0)
                {
                    elevator[currentFloor]--;
                    currentFloor--;
                }
                printf("Elevator is on floor %d.\n", currentFloor);
                break;

            case's':
                // Get the status of the elevator
                printf("Elevator is on floor %d.\n", currentFloor);
                printf("Passengers: ");
                for (int i = 0; i < MAX_PASSENGERS; i++)
                    printf("%s ", passengerName[i]);
                printf("\n");
                break;

            case 'q':
                // Quit the program
                exit(0);

            default:
                printf("Invalid command.\n");
                break;
        }
    }

    return 0;
}