//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 20
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    int destination;
    int time_in_elevator;
} Passenger;

void init_passengers(Passenger passengers[], int num_passengers) {
    for (int i = 0; i < num_passengers; i++) {
        passengers[i].floor = rand() % MAX_FLOORS;
        passengers[i].destination = rand() % MAX_FLOORS;
        passengers[i].time_in_elevator = 0;
    }
}

void print_passengers(Passenger passengers[], int num_passengers) {
    for (int i = 0; i < num_passengers; i++) {
        printf("Passenger %d: Floor %d -> %d (Time in elevator: %d)\n",
               i, passengers[i].floor, passengers[i].destination, passengers[i].time_in_elevator);
    }
}

int main() {
    srand(time(NULL));

    int num_passengers = rand() % MAX_PASSENGERS + 1;
    Passenger passengers[MAX_PASSENGERS];
    init_passengers(passengers, num_passengers);

    int num_floors = rand() % MAX_FLOORS + 1;

    printf("Simulating an elevator in a %d-floor building with %d passengers:\n", num_floors, num_passengers);
    printf("Passengers:\n");
    print_passengers(passengers, num_passengers);

    int elevator_floor = 0;
    while (1) {
        int max_wait_time = 0;
        for (int i = 0; i < num_passengers; i++) {
            int distance = abs(passengers[i].floor - elevator_floor);
            if (distance > max_wait_time) {
                max_wait_time = distance;
            }
        }

        elevator_floor += max_wait_time;
        if (elevator_floor >= num_floors) {
            elevator_floor = 0;
        }

        for (int i = 0; i < num_passengers; i++) {
            if (passengers[i].floor == elevator_floor) {
                passengers[i].time_in_elevator++;
                if (passengers[i].time_in_elevator >= 10) {
                    printf("Passenger %d has been waiting in the elevator for too long!\n", i);
                    exit(1);
                }
            } else if (passengers[i].floor < elevator_floor && passengers[i].floor >= 0) {
                passengers[i].time_in_elevator = 0;
            } else if (passengers[i].floor > elevator_floor && passengers[i].floor < num_floors) {
                passengers[i].time_in_elevator++;
                if (passengers[i].time_in_elevator >= 10) {
                    printf("Passenger %d has been waiting for the elevator for too long!\n", i);
                    exit(1);
                }
            }
        }

        printf("Elevator at floor %d\n", elevator_floor);
        print_passengers(passengers, num_passengers);

        if (elevator_floor == 0 && max_wait_time == 0) {
            break;
        }

        sleep(1);
    }

    printf("All passengers have reached their destinations.\n");

    return 0;
}