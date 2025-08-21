//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));

    int floors = 10;
    int current_floor = 0;
    int destination_floor = 0;
    int passengers = 0;

    int door_opening_time = 2;
    int elevator_movement_time = 4;
    int passenger_entering_time = 3;
    int passenger_exiting_time = 2;

    int current_time = 0;
    int elevator_state = 0;
    int passenger_state = 0;

    while (1) {
        current_time = clock();

        // Update current floor and destination floor
        current_floor = (current_floor + (rand() % 3)) % floors;
        destination_floor = (destination_floor + (rand() % 3)) % floors;

        // Check if there are passengers
        if (rand() % 100 < passengers / 10) {
            passengers++;
        }

        // Determine elevator state
        if (current_time % elevator_movement_time == 0 && current_floor!= destination_floor) {
            if (current_floor > destination_floor) {
                destination_floor = destination_floor - 1;
            } else {
                destination_floor = destination_floor + 1;
            }
            elevator_state = 1;
        } else {
            elevator_state = 0;
        }

        // Determine passenger state
        if (current_time % passenger_entering_time == 0 && current_floor == destination_floor) {
            passenger_state = 1;
        } else {
            passenger_state = 0;
        }

        // Open doors if elevator is at destination floor and there are passengers
        if (current_time % door_opening_time == 0 && elevator_state == 1 && passenger_state == 1) {
            printf("Opening doors...\n");
        }

        // Close doors if elevator is not at destination floor or there are no passengers
        if (current_time % door_opening_time == 0 && elevator_state == 0 && passenger_state == 0) {
            printf("Closing doors...\n");
        }

        // Move elevator if it is at destination floor and there are passengers
        if (current_time % elevator_movement_time == 0 && elevator_state == 1 && passenger_state == 1) {
            if (current_floor < destination_floor) {
                printf("Moving up...\n");
            } else {
                printf("Moving down...\n");
            }
            current_floor = destination_floor;
            destination_floor = current_floor;
        }

        // Allow passengers to exit if elevator is at destination floor and there are passengers
        if (current_time % passenger_exiting_time == 0 && elevator_state == 1 && passenger_state == 1) {
            passengers--;
            printf("Passengers exiting...\n");
        }

        // Allow passengers to enter if elevator is not at destination floor or there are no passengers
        if (current_time % passenger_entering_time == 0 && elevator_state == 0 && passenger_state == 0) {
            passengers++;
            printf("Passengers entering...\n");
        }

        // Print status update
        printf("Current floor: %d, Destination floor: %d, Passengers: %d, Elevator state: %d, Passenger state: %d\n", current_floor, destination_floor, passengers, elevator_state, passenger_state);
    }

    return 0;
}