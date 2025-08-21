//MISTRAL-7B DATASET v1.0 Category: Elevator Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#define MAX_FLOORS 10
#define MAX_PASSENGERS 50

typedef struct {
    int floor;
    bool is_entered;
} Passenger;

typedef struct {
    int current_floor;
    int destination_floor;
    int num_passengers;
    Passenger passengers[MAX_PASSENGERS];
} Elevator;

void generate_passenger_traffic(Elevator *elevator) {
    srand(time(NULL));
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        elevator->passengers[i].floor = rand() % MAX_FLOORS;
        elevator->passengers[i].is_entered = false;
    }
    elevator->num_passengers = MAX_PASSENGERS;
}

void move_elevator(Elevator *elevator) {
    int direction = rand() % 2;
    int floors_passed = 0;

    if (direction) {
        for (int floor = elevator->current_floor + 1; floor <= MAX_FLOORS; floor++) {
            printf("Elevator is on floor %d\n", floor);
            for (int i = 0; i < elevator->num_passengers; i++) {
                if (!elevator->passengers[i].is_entered && elevator->passengers[i].floor == floor) {
                    printf("Passenger %d enters the elevator\n", i + 1);
                    elevator->passengers[i].is_entered = true;
                }
            }
            floors_passed++;
            if (rand() % 100 > 50) {
                break;
            }
        }
        elevator->current_floor = elevator->current_floor + floors_passed;
    } else {
        for (int floor = elevator->current_floor - 1; floor >= 0; floor--) {
            printf("Elevator is on floor %d\n", floor);
            for (int i = 0; i < elevator->num_passengers; i++) {
                if (!elevator->passengers[i].is_entered && elevator->passengers[i].floor == floor) {
                    printf("Passenger %d enters the elevator\n", i + 1);
                    elevator->passengers[i].is_entered = true;
                }
            }
            floors_passed++;
            if (rand() % 100 > 50) {
                break;
            }
        }
        elevator->current_floor = elevator->current_floor - floors_passed;
    }
}

int main() {
    Elevator elevator = {0};
    generate_passenger_traffic(&elevator);
    int num_simulations = 10;

    for (int i = 0; i < num_simulations; i++) {
        elevator.current_floor = 0;
        move_elevator(&elevator);
    }

    return 0;
}