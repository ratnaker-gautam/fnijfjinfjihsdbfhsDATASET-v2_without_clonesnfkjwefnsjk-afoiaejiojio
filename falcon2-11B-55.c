//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define ELEVATOR_CAPACITY 4

int main()
{
    int floors[MAX_FLOORS];
    int elevator[ELEVATOR_CAPACITY];
    int current_floor;
    int requests[MAX_FLOORS];
    int num_requests;
    int num_floors;

    srand(time(0));

    for (int i = 0; i < MAX_FLOORS; i++) {
        floors[i] = rand() % MAX_FLOORS;
    }

    for (int i = 0; i < ELEVATOR_CAPACITY; i++) {
        elevator[i] = 0;
    }

    current_floor = 0;

    while (1) {
        printf("Current floor: %d\n", current_floor);
        for (int i = 0; i < MAX_FLOORS; i++) {
            requests[i] = 0;
        }

        printf("Enter requests (1-%d): ", MAX_FLOORS);
        scanf("%d", &num_requests);

        for (int i = 0; i < num_requests; i++) {
            scanf("%d", &requests[i]);
        }

        for (int i = 0; i < num_requests; i++) {
            if (requests[i] == 1) {
                elevator[elevator[current_floor] % ELEVATOR_CAPACITY] = requests[i];
                elevator[requests[i] % ELEVATOR_CAPACITY] = current_floor;
            } else if (requests[i] == 2) {
                if (elevator[current_floor] > 0) {
                    elevator[current_floor]--;
                    printf("Person %d leaves the elevator\n", elevator[current_floor]);
                } else {
                    printf("No more people on this floor\n");
                }
            } else if (requests[i] == 3) {
                elevator[current_floor]++;
                if (elevator[current_floor] >= ELEVATOR_CAPACITY) {
                    elevator[current_floor] = elevator[current_floor] % ELEVATOR_CAPACITY;
                }
                printf("Person %d enters the elevator\n", elevator[current_floor]);
            } else if (requests[i] == 4) {
                break;
            }
        }

        for (int i = 0; i < MAX_FLOORS; i++) {
            if (requests[i] == 1) {
                floors[requests[i] % MAX_FLOORS] = current_floor;
            }
        }

        current_floor = floors[rand() % MAX_FLOORS];
    }

    return 0;
}