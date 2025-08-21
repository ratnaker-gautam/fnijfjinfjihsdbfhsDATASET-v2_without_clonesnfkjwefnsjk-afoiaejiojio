//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSENGERS 10
#define BUILDING_FLOORS 20

int main(void) {
    int floor = 1;
    int passengers = 0;

    struct elevator_t {
        int current_floor;
        int current_passengers;
    };

    struct elevator_t elevator1;
    struct elevator_t elevator2;

    srand(time(NULL));

    while (1) {
        elevator1.current_floor = floor;
        elevator1.current_passengers = 0;

        elevator2.current_floor = floor;
        elevator2.current_passengers = 0;

        printf("Elevator 1 is at floor %d\n", elevator1.current_floor);
        printf("Elevator 2 is at floor %d\n", elevator2.current_floor);

        int passenger = rand() % MAX_PASSENGERS;

        if (passenger > 0 && passenger <= MAX_PASSENGERS) {
            elevator1.current_passengers++;

            if (passenger == 1) {
                printf("A passenger requests a ride to floor %d\n", passenger);
            } else {
                printf("Passengers %d requests a ride to floor %d\n", passenger, passenger);
            }

            if (passenger == 1) {
                elevator2.current_passengers++;
            } else {
                elevator2.current_passengers = elevator2.current_passengers + (passenger - 1);
            }
        }

        printf("Elevator 1 is now at floor %d with %d passengers\n", elevator1.current_floor, elevator1.current_passengers);
        printf("Elevator 2 is now at floor %d with %d passengers\n", elevator2.current_floor, elevator2.current_passengers);

        floor++;

        if (floor > BUILDING_FLOORS) {
            floor = 1;
        }

        if (passengers == 0 || floor > BUILDING_FLOORS) {
            printf("End of day!\n");
            break;
        }

        passengers++;
    }

    return 0;
}