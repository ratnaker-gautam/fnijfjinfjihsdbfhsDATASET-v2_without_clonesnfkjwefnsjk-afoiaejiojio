//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_OCCUPANTS 5

typedef struct {
    int current_floor;
    int total_occupants;
    int occupied[MAX_OCCUPANTS];
} Elevator;

void initialize_elevator(Elevator* elevator) {
    elevator->current_floor = 0; // Ground floor
    elevator->total_occupants = 0;
    for(int i = 0; i < MAX_OCCUPANTS; i++) {
        elevator->occupied[i] = -1; // Occupied slots initialized to -1
    }
}

void display_elevator_state(Elevator* elevator) {
    printf("\nElevator is currently at floor %d with %d occupant(s): ", 
           elevator->current_floor, elevator->total_occupants);
    for(int i = 0; i < elevator->total_occupants; i++) {
        printf("%d ", elevator->occupied[i]);
    }
    printf("\n");
}

int add_occupant(Elevator* elevator, int occupant_id) {
    if (elevator->total_occupants < MAX_OCCUPANTS) {
        elevator->occupied[elevator->total_occupants++] = occupant_id;
        printf("Occupant %d entered the elevator.\n", occupant_id);
        return 1; 
    } else {
        printf("Elevator is full! Occupant %d cannot enter.\n", occupant_id);
        return 0;
    }
}

int remove_occupant(Elevator* elevator, int occupant_id) {
    for (int i = 0; i < elevator->total_occupants; i++) {
        if (elevator->occupied[i] == occupant_id) {
            printf("Occupant %d exited the elevator.\n", occupant_id);
            for (int j = i; j < elevator->total_occupants - 1; j++) {
                elevator->occupied[j] = elevator->occupied[j + 1];
            }
            elevator->occupied[--elevator->total_occupants] = -1; // Reset last position
            return 1; 
        }
    }
    printf("Occupant %d not found in the elevator.\n", occupant_id);
    return 0; 
}

void move_elevator(Elevator* elevator, int destination_floor) {
    if (destination_floor < 0 || destination_floor >= MAX_FLOORS) {
        printf("Invalid floor! Please select a floor between 0 and %d.\n", MAX_FLOORS - 1);
        return;
    }
    
    printf("Moving the elevator from floor %d to floor %d...\n", 
           elevator->current_floor, destination_floor);
    elevator->current_floor = destination_floor;
    
    display_elevator_state(elevator);
}

void surprise_event(Elevator* elevator) {
    srand(time(0));
    int random_event = rand() % 3; // Randomly choose an event
    switch(random_event) {
        case 0: 
            printf("Surprise! The elevator plays a cheerful jingle!\n");
            break;
        case 1: 
            printf("Surprise! An unexpected guest entered the elevator!\n");
            add_occupant(elevator, rand() % 100); 
            break;
        case 2: 
            printf("Surprise! All occupants are now dancing!\n");
            break;
    }
}

int main() {
    Elevator elevator;
    initialize_elevator(&elevator);
    
    move_elevator(&elevator, 1);
    add_occupant(&elevator, 10);
    move_elevator(&elevator, 3);
    add_occupant(&elevator, 20);
    
    surprise_event(&elevator);

    move_elevator(&elevator, 2);
    remove_occupant(&elevator, 10);
    surprise_event(&elevator);
    
    move_elevator(&elevator, 1);
    add_occupant(&elevator, 30);
    surprise_event(&elevator);
    
    move_elevator(&elevator, 4);
    remove_occupant(&elevator, 20);
    move_elevator(&elevator, 5);

    while (elevator.current_floor < MAX_FLOORS - 1) {
        move_elevator(&elevator, elevator.current_floor + 1);
        surprise_event(&elevator);
    }

    printf("Elevator simulation ended. Thank you for riding!\n");
    return 0;
}