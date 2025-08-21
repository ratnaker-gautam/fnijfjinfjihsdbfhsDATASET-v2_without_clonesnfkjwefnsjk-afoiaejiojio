//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define elevator capacity
#define CAPACITY 10

// Define number of floors
#define FLOORS 10

// Define number of elevators
#define ELEVATORS 3

// Define elevator status
#define IDLE 0
#define MOVING 1
#define STOPPED 2

// Define elevator direction
#define UP 1
#define DOWN 2

// Define elevator structure
typedef struct {
    int status;
    int direction;
    int current_floor;
    int destination_floor;
} Elevator;

// Define elevator array
Elevator elevators[ELEVATORS];

// Define elevator request queue
typedef struct {
    int floor;
    int elevator;
} Request;

Request request_queue[FLOORS];

// Define elevator request queue functions
void enqueue_request(int floor, int elevator) {
    request_queue[floor].floor = floor;
    request_queue[floor].elevator = elevator;
}

int dequeue_request() {
    int floor = -1;
    for(int i=0; i<FLOORS; i++) {
        if(request_queue[i].floor!= -1) {
            floor = i;
            break;
        }
    }
    if(floor!= -1) {
        request_queue[floor] = (Request) { -1, -1 };
    }
    return floor;
}

// Define elevator movement functions
void move_elevator(Elevator* elevator) {
    if(elevator->direction == UP) {
        elevator->current_floor++;
    } else {
        elevator->current_floor--;
    }
}

void stop_elevator(Elevator* elevator) {
    elevator->status = STOPPED;
}

// Define elevator control functions
void control_elevators() {
    for(int i=0; i<ELEVATORS; i++) {
        Elevator* elevator = &elevators[i];
        if(elevator->status == IDLE) {
            int floor = dequeue_request();
            if(floor!= -1) {
                elevator->status = MOVING;
                elevator->current_floor = floor;
                elevator->direction = (floor < elevator->destination_floor)? UP : DOWN;
            }
        } else if(elevator->status == MOVING) {
            move_elevator(elevator);
            if(elevator->current_floor == elevator->destination_floor) {
                elevator->status = IDLE;
            }
        }
    }
}

// Define main function
int main() {
    srand(time(NULL));

    // Initialize elevators
    for(int i=0; i<ELEVATORS; i++) {
        elevators[i].status = IDLE;
        elevators[i].direction = 0;
        elevators[i].current_floor = rand() % FLOORS;
        elevators[i].destination_floor = rand() % FLOORS;
    }

    // Simulate elevator control for 1000 requests
    for(int i=0; i<1000; i++) {
        int elevator = rand() % ELEVATORS;
        int floor = rand() % FLOORS;
        enqueue_request(floor, elevator);
    }

    // Control elevators for 1000 steps
    for(int i=0; i<1000; i++) {
        control_elevators();
    }

    return 0;
}