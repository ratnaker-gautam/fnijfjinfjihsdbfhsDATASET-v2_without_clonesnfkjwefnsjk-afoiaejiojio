//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_ELEVATORS 3

// Elevator structure
typedef struct {
    int floor;
    int direction;
    int speed;
} Elevator;

// Function prototypes
void create_elevators(Elevator elevators[]);
void move_elevator(Elevator* elevator, int speed);
void request_elevator(int floor, Elevator elevators[], int num_elevators);
int get_closest_elevator(int floor, Elevator elevators[], int num_elevators);

int main() {
    srand(time(NULL));

    Elevator elevators[NUM_ELEVATORS];
    create_elevators(elevators);

    int num_requests = 20;
    for (int i = 0; i < num_requests; i++) {
        int floor = rand() % NUM_FLOORS + 1;
        request_elevator(floor, elevators, NUM_ELEVATORS);
        sleep(1);
    }

    return 0;
}

void create_elevators(Elevator elevators[]) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS + 1;
        elevators[i].direction = rand() % 2? 1 : -1;
        elevators[i].speed = rand() % 3 + 1;
    }
}

void move_elevator(Elevator* elevator, int speed) {
    elevator->floor += elevator->direction * speed;
    if (elevator->floor <= 0) {
        elevator->floor = NUM_FLOORS;
    } else if (elevator->floor >= NUM_FLOORS) {
        elevator->floor = 1;
    }
}

void request_elevator(int floor, Elevator elevators[], int num_elevators) {
    int closest_elevator = get_closest_elevator(floor, elevators, num_elevators);
    move_elevator(&elevators[closest_elevator], elevators[closest_elevator].speed);
}

int get_closest_elevator(int floor, Elevator elevators[], int num_elevators) {
    int closest_elevator = 0;
    int min_distance = abs(elevators[0].floor - floor);

    for (int i = 1; i < num_elevators; i++) {
        int distance = abs(elevators[i].floor - floor);
        if (distance < min_distance) {
            min_distance = distance;
            closest_elevator = i;
        }
    }

    return closest_elevator;
}