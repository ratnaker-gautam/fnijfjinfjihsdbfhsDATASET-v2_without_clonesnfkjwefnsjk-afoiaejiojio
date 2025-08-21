//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5

typedef struct {
    int id;
    int current_floor;
    int destination_floor;
} Passenger;

typedef struct {
    int current_floor;
    int direction; // 1 for up, -1 for down, 0 for idle
    Passenger* passengers[MAX_PASSENGERS];
    int passenger_count;
} Elevator;

void initialize_elevator(Elevator* elevator) {
    elevator->current_floor = 0; // Start at ground level
    elevator->direction = 0; // Idle
    elevator->passenger_count = 0;
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        elevator->passengers[i] = NULL;
    }
}

void add_passenger(Elevator* elevator, Passenger* passenger) {
    if (elevator->passenger_count < MAX_PASSENGERS) {
        elevator->passengers[elevator->passenger_count] = passenger;
        elevator->passenger_count++;
    } else {
        printf("Elevator full, can't add Passenger %d to the ride!\n", passenger->id);
    }
}

void remove_passenger(Elevator* elevator, int passenger_id) {
    for (int i = 0; i < elevator->passenger_count; i++) {
        if (elevator->passengers[i]->id == passenger_id) {
            printf("Passenger %d has exited the elevator at floor %d.\n", passenger_id, elevator->current_floor);
            free(elevator->passengers[i]);
            elevator->passengers[i] = elevator->passengers[elevator->passenger_count - 1];
            elevator->passenger_count--;
            return;
        }
    }
    printf("Passenger %d not found in the elevator.\n", passenger_id);
}

void move_elevator(Elevator* elevator) {
    // Move based on the current direction
    if (elevator->direction == 1 && elevator->current_floor < MAX_FLOORS - 1) {
        elevator->current_floor++;
    } else if (elevator->direction == -1 && elevator->current_floor > 0) {
        elevator->current_floor--;
    } else {
        elevator->direction = 0; // If reached the limit, idle
    }
}

void simulate_elevator(Elevator* elevator) {
    while (1) {
        printf("Elevator is at floor %d.\n", elevator->current_floor);
        
        // Randomly decide direction if elevator is idle
        if (elevator->direction == 0) {
            elevator->direction = rand() % 2 == 0 ? 1 : -1; // Randomly choose up or down
        }

        move_elevator(elevator);

        // Check if any passenger needs to exit
        for (int i = 0; i < elevator->passenger_count; i++) {
            if (elevator->passengers[i]->destination_floor == elevator->current_floor) {
                remove_passenger(elevator, elevator->passengers[i]->id);
            }
        }

        sleep(2); // Simulate time taken to move to the next floor

        // Randomly generate new passengers (simulating the desolate world)
        if (rand() % 5 == 0) {
            Passenger* new_passenger = malloc(sizeof(Passenger));
            new_passenger->id = rand() % 1000; // Random passenger ID
            new_passenger->current_floor = elevator->current_floor;
            new_passenger->destination_floor = rand() % MAX_FLOORS;
            printf("New Passenger %d entering at floor %d, destination floor %d.\n",
                   new_passenger->id, new_passenger->current_floor, new_passenger->destination_floor);
            add_passenger(elevator, new_passenger);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Elevator elevator;
    initialize_elevator(&elevator);

    printf("Welcome to the Post-Apocalyptic Elevator Simulator!\n");
    printf("Beware, survivors are scarce!\n");
    printf("Starting elevator simulation...\n");

    simulate_elevator(&elevator);

    return 0;
}