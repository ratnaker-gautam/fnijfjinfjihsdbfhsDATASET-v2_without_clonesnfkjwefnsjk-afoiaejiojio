//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 4

struct {
    int destination;
    int current_floor;
} passenger[MAX_PASSENGERS];

int main() {
    srand(time(NULL));
    int num_passengers = rand() % (MAX_PASSENGERS - 1) + 1;
    int num_floors = rand() % (MAX_FLOORS - 1) + 1;

    printf("Elevator Simulation\n");
    printf("Number of passengers: %d\n", num_passengers);
    printf("Number of floors: %d\n", num_floors);

    for (int i = 0; i < num_passengers; i++) {
        passenger[i].destination = rand() % num_floors;
        passenger[i].current_floor = rand() % num_floors;
    }

    int current_floor = 0;
    int direction = 1;
    int elevator_capacity = num_passengers;

    while (1) {
        system("clear");
        printf("Current floor: %d\n", current_floor);
        for (int i = 0; i < num_floors; i++) {
            printf("%d ", i);
        }
        printf("\n");

        for (int i = 0; i < num_passengers; i++) {
            if (passenger[i].current_floor == current_floor) {
                printf("Passenger %d: %d\n", i + 1, passenger[i].destination);
            }
        }

        int key = getchar();

        if (key == 'u') {
            if (current_floor < num_floors - 1 && elevator_capacity > 0) {
                current_floor++;
                elevator_capacity--;
            }
        } else if (key == 'd') {
            if (current_floor > 0 && elevator_capacity > 0) {
                current_floor--;
                elevator_capacity--;
            }
        } else if (key == 'o') {
            system("clear");
            printf("Current floor: %d\n", current_floor);
            for (int i = 0; i < num_floors; i++) {
                printf("%d ", i);
            }
            printf("\n");

            for (int i = 0; i < num_passengers; i++) {
                if (passenger[i].current_floor == current_floor) {
                    printf("Passenger %d: %d\n", i + 1, passenger[i].destination);
                }
            }

            printf("Press enter to continue...\n");
            getchar();
        } else if (key == 'q') {
            break;
        }
    }

    return 0;
}