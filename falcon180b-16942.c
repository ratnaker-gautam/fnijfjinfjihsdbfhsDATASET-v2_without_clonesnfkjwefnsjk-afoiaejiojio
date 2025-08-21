//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_PASSENGERS 10

typedef struct {
    int current_floor;
    int destination_floor;
    int passenger_count;
} Elevator;

Elevator elevator;
int passenger_count = 0;
int passenger_arrival_time = 0;
int passenger_destination_floor = 0;

void init_elevator() {
    elevator.current_floor = 1;
    elevator.destination_floor = 1;
    elevator.passenger_count = 0;
}

void add_passenger() {
    passenger_count++;
    passenger_arrival_time = rand() % 30; // simulate random arrival time between 0 and 30 seconds
}

void remove_passenger() {
    passenger_count--;
}

void move_elevator() {
    printf("Elevator moving from floor %d to floor %d\n", elevator.current_floor, elevator.destination_floor);
    elevator.current_floor = elevator.destination_floor;
}

int main() {
    srand(time(NULL));
    init_elevator();

    while (1) {
        if (passenger_count > 0) {
            if (passenger_arrival_time == 0) {
                int passenger_destination_floor = rand() % MAX_FLOORS + 1;
                printf("Passenger arrived, going to floor %d\n", passenger_destination_floor);
                elevator.destination_floor = passenger_destination_floor;
            } else {
                passenger_arrival_time--;
            }
        } else {
            int idle_time = rand() % 30 + 5; // simulate random idle time between 5 and 35 seconds
            printf("Elevator idle for %d seconds\n", idle_time);
            sleep(idle_time);
        }
    }

    return 0;
}