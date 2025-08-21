//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 10
#define NUM_PASSENGERS 20
#define MAX_WAIT_TIME 10

int main() {
    int passengers[NUM_PASSENGERS];
    int num_passengers = 0;
    int elevator_pos = 0;
    int elevator_dir = 1;
    int elevator_wait_time = 0;
    int floor_request[NUM_PASSENGERS];
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i] = rand() % NUM_FLOORS;
        floor_request[i] = passengers[i];
    }

    while (num_passengers < NUM_PASSENGERS) {
        printf("Waiting for passengers...\n");
        fflush(stdout);
        usleep(100000);
    }

    while (num_passengers > 0) {
        elevator_wait_time = 0;

        while (elevator_wait_time < MAX_WAIT_TIME) {
            if (elevator_pos == passengers[0]) {
                elevator_dir = 1;
            } else if (elevator_pos > passengers[0]) {
                elevator_dir = -1;
            }

            elevator_pos += elevator_dir;
            elevator_wait_time++;

            if (elevator_pos == passengers[0]) {
                break;
            }
        }

        if (elevator_wait_time == MAX_WAIT_TIME) {
            printf("Elevator timed out waiting for passengers.\n");
            fflush(stdout);
        } else {
            printf("Elevator picked up passengers at floor %d.\n", passengers[0]);
            fflush(stdout);

            for (i = 0; i < num_passengers; i++) {
                if (floor_request[i] == passengers[0]) {
                    floor_request[i] = -1;
                }
            }

            num_passengers--;
        }

        elevator_pos = 0;
        elevator_dir = 1;
        elevator_wait_time = 0;
    }

    return 0;
}