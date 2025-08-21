//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct {
    int floor;
    int passengers;
} Floor;

Floor floors[MAX_FLOORS];

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_FLOORS; i++) {
        int floor = rand() % (i + 1);
        floors[i].floor = floor;
        floors[i].passengers = 0;
    }

    int currentFloor = 0;
    int passengers = 0;

    while (1) {
        printf("\nIn the medieval kingdom of 'Coderland', there is an elevator that can travel between %d floors.\n", MAX_FLOORS);
        printf("The current floor is %d.\n", currentFloor);

        if (currentFloor == MAX_FLOORS) {
            printf("The elevator has reached the top floor. It cannot go any higher.\n");
            break;
        }

        int numPassengers = rand() % MAX_PASSENGERS;
        for (int i = 0; i < numPassengers; i++) {
            int passengerFloor = rand() % (currentFloor + 1);
            printf("A passenger arrives and requests to go to floor %d.\n", passengerFloor);

            if (passengerFloor == currentFloor) {
                printf("The passenger is already on the current floor.\n");
                passengers++;
                continue;
            }

            printf("The elevator moves to floor %d to pick up the passenger.\n", passengerFloor);
            currentFloor = passengerFloor;
        }

        printf("The elevator reaches floor %d and picks up %d passengers.\n", currentFloor, passengers);

        passengers = 0;

        printf("The elevator moves to the next floor.\n");
        currentFloor++;
    }

    printf("The elevator simulation has ended.\n");

    return 0;
}