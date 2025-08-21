//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define MAX_PASSENGERS 10
#define MAX_WAIT_TIME 10

int passengers[NUM_FLOORS];
int current_floor;
int elevator_direction;
int elevator_speed;

void initialize_elevator() {
    srand(time(NULL));
    for (int i = 0; i < NUM_FLOORS; i++) {
        passengers[i] = rand() % MAX_PASSENGERS;
    }
    current_floor = rand() % NUM_FLOORS;
    elevator_direction = 1;
    elevator_speed = rand() % 3 + 1;
}

void print_elevator_status() {
    printf("Current floor: %d\n", current_floor);
    printf("Elevator direction: %s\n", elevator_direction == 1? "up" : "down");
    printf("Elevator speed: %d\n", elevator_speed);
}

void move_elevator(int destination_floor) {
    int distance = abs(current_floor - destination_floor);
    int time_to_travel = distance * elevator_speed;
    printf("The elevator is traveling %d floors and will take %d seconds.\n", distance, time_to_travel);
    for (int i = 0; i < time_to_travel; i++) {
        printf("The elevator is moving...\n");
        sleep(1);
    }
    current_floor = destination_floor;
}

void pick_up_passengers(int floor) {
    int num_passengers = passengers[floor];
    printf("Picking up %d passengers on floor %d.\n", num_passengers, floor);
    for (int i = 0; i < num_passengers; i++) {
        printf("Passenger %d has been picked up.\n", i + 1);
    }
}

void drop_off_passengers(int floor) {
    int num_passengers = passengers[floor];
    printf("Dropping off %d passengers on floor %d.\n", num_passengers, floor);
    for (int i = 0; i < num_passengers; i++) {
        printf("Passenger %d has been dropped off.\n", i + 1);
    }
}

int main() {
    initialize_elevator();
    int num_rides = rand() % 10 + 1;
    for (int i = 0; i < num_rides; i++) {
        int destination_floor = rand() % NUM_FLOORS;
        move_elevator(destination_floor);
        pick_up_passengers(current_floor);
        if (destination_floor!= current_floor) {
            drop_off_passengers(destination_floor);
        }
    }
    return 0;
}