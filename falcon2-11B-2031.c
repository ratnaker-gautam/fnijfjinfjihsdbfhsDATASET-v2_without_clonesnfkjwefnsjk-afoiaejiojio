//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    // Define elevator parameters
    int num_floors = 10;
    int elevator_speed = 1;
    int current_floor = 0;
    int destination_floor = 0;
    int elevator_status = 0; // 0 = idle, 1 = moving up, 2 = moving down, 3 = stopped

    // Initialize random seed for elevator movement
    srand(time(NULL));

    // Infinite loop to simulate elevator operation
    while (1) {
        // Print current status of elevator
        printf("Current Floor: %d\n", current_floor);

        // Check for user input
        char c = getchar();

        // Check if user enters a number
        if (c >= '0' && c <= '9') {
            destination_floor = c - '0';

            // Check if destination floor is within elevator range
            if (destination_floor >= 0 && destination_floor < num_floors) {
                // Move elevator to destination floor
                if (current_floor > destination_floor) {
                    elevator_status = 2;
                } else {
                    elevator_status = 1;
                }

                // Simulate elevator movement
                while (elevator_status!= 3) {
                    if (elevator_status == 1) {
                        current_floor++;
                    } else {
                        current_floor--;
                    }

                    usleep(elevator_speed * 1000); // Sleep for elevator speed in milliseconds
                }

                // Stop elevator and update status
                elevator_status = 3;
                printf("Elevator Stopped at Floor %d\n", current_floor);
            } else {
                printf("Invalid Floor Number. Please enter a number between 0 and %d\n", num_floors - 1);
            }
        } else {
            printf("Invalid Input. Please enter a number\n");
        }
    }

    return 0;
}