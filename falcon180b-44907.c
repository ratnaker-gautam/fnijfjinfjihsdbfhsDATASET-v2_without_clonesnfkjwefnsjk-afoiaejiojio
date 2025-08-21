//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MAX_PASSENGERS 10
#define MAX_WAIT_TIME 30
#define MAX_TRAVEL_TIME 15

typedef struct {
    int floor;
    int destination;
    int wait_time;
    int travel_time;
    int arrival_time;
} Passenger;

void generate_passengers(Passenger passengers[], int num_passengers) {
    srand(time(NULL));
    for (int i = 0; i < num_passengers; i++) {
        passengers[i].floor = rand() % NUM_FLOORS;
        passengers[i].destination = rand() % NUM_FLOORS;
        passengers[i].wait_time = rand() % MAX_WAIT_TIME;
        passengers[i].travel_time = rand() % MAX_TRAVEL_TIME;
        passengers[i].arrival_time = 0;
    }
}

void print_passengers(Passenger passengers[], int num_passengers) {
    for (int i = 0; i < num_passengers; i++) {
        printf("Passenger %d: Floor %d -> %d, Wait Time: %d, Travel Time: %d\n", i+1, passengers[i].floor, passengers[i].destination, passengers[i].wait_time, passengers[i].travel_time);
    }
}

void simulate_elevator(Passenger passengers[], int num_passengers, int elevator_speed) {
    int current_floor = 0;
    int current_time = 0;
    int num_stops = 0;

    while (current_time < MAX_WAIT_TIME * num_passengers) {
        for (int i = 0; i < num_passengers; i++) {
            if (passengers[i].arrival_time == current_time && passengers[i].floor!= current_floor) {
                printf("Elevator stops at floor %d to pick up passenger %d\n", passengers[i].floor, i+1);
                current_floor = passengers[i].floor;
                num_stops++;
            }
        }

        if (num_stops == 0) {
            printf("Elevator is idle at floor %d\n", current_floor);
        }

        current_time++;
    }

    printf("Simulation complete!\n");
}

int main() {
    Passenger passengers[MAX_PASSENGERS];
    int num_passengers = rand() % MAX_PASSENGERS + 1;
    generate_passengers(passengers, num_passengers);
    print_passengers(passengers, num_passengers);
    simulate_elevator(passengers, num_passengers, 1);

    return 0;
}