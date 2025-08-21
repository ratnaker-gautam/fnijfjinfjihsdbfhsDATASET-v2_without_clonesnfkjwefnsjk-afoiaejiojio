//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct elevator {
    int current_floor;
    int destination_floor;
    int direction;
};

struct person {
    int current_floor;
    int destination_floor;
};

void elevator_move(struct elevator *elevator) {
    if (elevator->direction == 1) {
        elevator->current_floor++;
    } else {
        elevator->current_floor--;
    }
}

int main() {
    srand(time(NULL));

    int num_floors = rand() % 20 + 10; // random number of floors
    int num_people = rand() % 20 + 1; // random number of people

    struct elevator elevator;
    struct person people[num_people];

    elevator.current_floor = rand() % num_floors;
    elevator.destination_floor = rand() % num_floors;
    elevator.direction = 1;

    for (int i = 0; i < num_people; i++) {
        people[i].current_floor = rand() % num_floors;
        people[i].destination_floor = rand() % num_floors;
    }

    int current_floor = elevator.current_floor;
    int num_requests = 0;

    while (1) {
        system("clear");
        printf("Current floor: %d\n", current_floor);
        printf("Elevator status: ");
        if (elevator.direction == 1) {
            printf("Going up\n");
        } else {
            printf("Going down\n");
        }

        int requests = 0;
        for (int i = 0; i < num_people; i++) {
            if (people[i].current_floor == current_floor && people[i].destination_floor!= current_floor) {
                requests++;
            }
        }

        if (requests > 0) {
            printf("Requests: %d\n", requests);
            num_requests += requests;
        } else {
            printf("No requests\n");
        }

        if (elevator.current_floor == elevator.destination_floor) {
            elevator_move(&elevator);
        }

        if (num_requests == 0) {
            elevator_move(&elevator);
        }

        for (int i = 0; i < num_people; i++) {
            if (people[i].current_floor == current_floor && people[i].destination_floor!= current_floor) {
                printf("Person %d requests the elevator\n", i + 1);
            }
        }

        printf("\n");
        sleep(1);
    }

    return 0;
}