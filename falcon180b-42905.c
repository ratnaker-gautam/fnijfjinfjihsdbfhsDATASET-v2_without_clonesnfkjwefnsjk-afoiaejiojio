//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 20
#define MAX_DESTINATIONS 100

typedef struct {
    int current_floor;
    int destination_floor;
    int direction;
    int passenger_count;
} Elevator;

typedef struct {
    int id;
    int current_floor;
    int destination_floor;
    int passenger_count;
} Passenger;

int main() {
    srand(time(NULL));

    Elevator elevators[MAX_FLOORS];
    Passenger passengers[MAX_PASSENGERS];

    int num_elevators = rand() % MAX_FLOORS + 1;
    int num_passengers = rand() % MAX_PASSENGERS + 1;

    for (int i = 0; i < num_elevators; i++) {
        elevators[i].current_floor = rand() % MAX_FLOORS;
        elevators[i].destination_floor = rand() % MAX_FLOORS;
        elevators[i].direction = rand() % 2;
        elevators[i].passenger_count = 0;
    }

    for (int i = 0; i < num_passengers; i++) {
        passengers[i].id = i + 1;
        passengers[i].current_floor = rand() % MAX_FLOORS;
        passengers[i].destination_floor = rand() % MAX_FLOORS;
        passengers[i].passenger_count = 0;
    }

    while (1) {
        for (int i = 0; i < num_elevators; i++) {
            if (elevators[i].passenger_count == 0) {
                for (int j = 0; j < num_passengers; j++) {
                    if (passengers[j].current_floor == elevators[i].current_floor &&
                        passengers[j].destination_floor == elevators[i].destination_floor) {
                        elevators[i].passenger_count++;
                        passengers[j].passenger_count++;
                        break;
                    }
                }
            }
        }

        for (int i = 0; i < num_elevators; i++) {
            if (elevators[i].passenger_count > 0) {
                elevators[i].current_floor = elevators[i].destination_floor;
                for (int j = 0; j < num_passengers; j++) {
                    if (passengers[j].passenger_count == i + 1) {
                        passengers[j].current_floor = elevators[i].destination_floor;
                    }
                }
            }
        }

        for (int i = 0; i < num_passengers; i++) {
            if (passengers[i].passenger_count == 0) {
                printf("Passenger %d has reached their destination.\n", passengers[i].id);
            }
        }
    }

    return 0;
}