//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int floors = 10; // Number of floors in the building
    int currentFloor = 1; // Current floor of the elevator
    int destinationFloor = 0; // Destination floor of the elevator

    while (1) {
        printf("Current floor: %d\n", currentFloor);
        printf("Destination floor: %d\n", destinationFloor);

        // Prompt user for input
        printf("Enter a command: ");
        char command = getchar();

        // Process user input
        switch (command) {
            case '1': // Go up one floor
                if (currentFloor == floors) {
                    printf("Already at the top floor\n");
                } else {
                    currentFloor++;
                }
                break;
            case '2': // Go down one floor
                if (currentFloor == 1) {
                    printf("Already at the bottom floor\n");
                } else {
                    currentFloor--;
                }
                break;
            case '3': // Go to a specific floor
                printf("Enter the floor number: ");
                int floorNumber = getchar();
                if (floorNumber >= 1 && floorNumber <= floors) {
                    destinationFloor = floorNumber;
                } else {
                    printf("Invalid floor number\n");
                }
                break;
            case 'q': // Quit the program
                exit(0);
                break;
            default: // Invalid command
                printf("Invalid command\n");
                break;
        }

        // Display elevator status
        printf("Elevator status: %d -> %d\n", currentFloor, destinationFloor);
    }

    return 0;
}