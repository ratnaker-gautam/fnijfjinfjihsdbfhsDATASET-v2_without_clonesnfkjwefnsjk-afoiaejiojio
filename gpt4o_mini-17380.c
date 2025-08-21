//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct {
    int id;
    int destination;
} Passenger;

typedef struct {
    int current_floor;
    bool doors_open;
    Passenger passengers[MAX_PASSENGERS];
    int passenger_count;
} Elevator;

void initialize_elevator(Elevator *elevator) {
    elevator->current_floor = 0;
    elevator->doors_open = false;
    elevator->passenger_count = 0;
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        elevator->passengers[i].id = -1; // Initialize with no passenger
    }
}

void open_doors(Elevator *elevator) {
    elevator->doors_open = true;
    printf("Elevator doors opened at floor %d.\n", elevator->current_floor);
}

void close_doors(Elevator *elevator) {
    elevator->doors_open = false;
    printf("Elevator doors closed.\n");
}

void board_passenger(Elevator *elevator, int passenger_id, int destination) {
    if (elevator->passenger_count < MAX_PASSENGERS) {
        elevator->passengers[elevator->passenger_count].id = passenger_id;
        elevator->passengers[elevator->passenger_count].destination = destination;
        elevator->passenger_count++;
        printf("Passenger %d boarded the elevator to floor %d.\n", passenger_id, destination);
    } else {
        printf("Elevator is full! Passenger %d could not board.\n", passenger_id);
    }
}

void disembark_passengers(Elevator *elevator) {
    for (int i = 0; i < elevator->passenger_count; i++) {
        if (elevator->passengers[i].destination == elevator->current_floor) {
            printf("Passenger %d has departed at floor %d.\n", elevator->passengers[i].id,
                   elevator->current_floor);
            elevator->passengers[i].id = -1; // Mark as departed
        }
    }
    // Remove departed passengers from the array
    for (int i = 0; i < elevator->passenger_count; i++) {
        if (elevator->passengers[i].id == -1) {
            for (int j = i; j < elevator->passenger_count - 1; j++) {
                elevator->passengers[j] = elevator->passengers[j + 1];
            }
            elevator->passenger_count--;
            i--; // Adjust index because we removed a passenger
        }
    }
}

void move_elevator(Elevator *elevator, int target_floor) {
    if (target_floor >= 0 && target_floor < MAX_FLOORS) {
        close_doors(elevator);
        sleep(1); // Simulate travel time
        elevator->current_floor = target_floor;
        printf("Elevator is now at floor %d.\n", elevator->current_floor);
        open_doors(elevator);
        disembark_passengers(elevator);
    } else {
        printf("Invalid floor: %d\n", target_floor);
    }
}

int main() {
    Elevator elevator;
    initialize_elevator(&elevator);

    srand(time(NULL)); // Seed for random number generation

    // Simulate several floors selected randomly
    for (int i = 0; i < 5; i++) {
        int destination_floor = rand() % MAX_FLOORS;
        board_passenger(&elevator, i, destination_floor);
        move_elevator(&elevator, destination_floor);
    }

    // Final status of the elevator
    printf("Elevator simulation complete. Current floor: %d, Passengers remaining: %d\n",
           elevator.current_floor, elevator.passenger_count);
    
    return 0;
}