//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define ELEVATOR_CAPACITY 5
#define FLOORS 5
#define MIN_FLOOR 0
#define MAX_FLOOR FLOORS-1

// Elevator status
typedef enum {
MOVING_UP,
MOVING_DOWN,
IDLE
} elevator_status;

// Passenger status
typedef enum {
WAITING,
RIDING,
EXITED
} passenger_status;

// Elevator
typedef struct elevator {
int current_floor;
elevator_status status;
} elevator;

// Passenger
typedef struct passenger {
int destination_floor;
passenger_status status;
} passenger;

// Main function
int main() {
// Initialize random number generator
srand(time(NULL));

// Create elevator
elevator elevator1 = {0, IDLE};

// Create passengers
passenger passengers[10];
for (int i = 0; i < 10; i++) {
passengers[i].destination_floor = rand() % FLOORS;
passengers[i].status = WAITING;
}

// Simulation loop
while (1) {
// Check for passengers waiting on each floor
for (int i = 0; i < FLOORS; i++) {
for (int j = 0; j < 10; j++) {
if (passengers[j].status == WAITING && passengers[j].destination_floor == i) {
// Passenger enters elevator
passengers[j].status = RIDING;
// Elevator moves to the passenger's floor
elevator1.current_floor = i;
elevator1.status = MOVING_UP;
break;
}
}
}

// Check if elevator is moving
if (elevator1.status != IDLE) {
// Elevator moves one floor up or down
if (elevator1.status == MOVING_UP) {
elevator1.current_floor++;
} else if (elevator1.status == MOVING_DOWN) {
elevator1.current_floor--;
}

// Check if elevator has reached the passenger's destination floor
for (int i = 0; i < 10; i++) {
if (passengers[i].status == RIDING && passengers[i].destination_floor == elevator1.current_floor) {
// Passenger exits elevator
passengers[i].status = EXITED;
}
}
}

// Check if there are any passengers waiting to exit the elevator
for (int i = 0; i < 10; i++) {
if (passengers[i].status == RIDING && passengers[i].destination_floor == elevator1.current_floor) {
// Passenger exits elevator
passengers[i].status = EXITED;
}
}

// Check if elevator is empty
int all_passengers_exited = 1;
for (int i = 0; i < 10; i++) {
if (passengers[i].status != EXITED) {
all_passengers_exited = 0;
break;
}
}

// If elevator is empty, set it to IDLE
if (all_passengers_exited) {
elevator1.status = IDLE;
}
}

return 0;
}