//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5
#define FLOOR_HEIGHT 5.0

typedef struct {
    int floor;
    int direction;
    int passengers;
} Floor;

int main() {
    Floor floors[MAX_FLOORS];
    int floors_count = MAX_FLOORS;
    srand(time(NULL));

    for (int i = 0; i < MAX_FLOORS; i++) {
        floors[i].floor = rand() % MAX_FLOORS;
        floors[i].direction = 0;
        floors[i].passengers = 0;
    }

    int elevator_floor = 0;
    int passengers_count = 0;

    while (1) {
        printf("Elevator Floor: %d\n", elevator_floor);

        if (passengers_count >= MAX_PASSENGERS) {
            int random_floor = rand() % MAX_FLOORS;
            if (floors[random_floor].passengers > 0) {
                elevator_floor = random_floor;
                printf("Passenger removed from floor %d\n", random_floor);
            } else {
                printf("Elevator cannot accommodate more passengers\n");
                break;
            }
        }

        printf("Passengers waiting: %d\n", passengers_count);
        printf("Passengers arriving: %d\n", rand() % 10);

        if (floors[elevator_floor].passengers < MAX_PASSENGERS) {
            if (elevator_floor + 1 < MAX_FLOORS) {
                elevator_floor++;
            } else {
                elevator_floor = 0;
            }
        } else if (floors[elevator_floor].passengers >= MAX_PASSENGERS) {
            if (floors[elevator_floor].direction == -1) {
                elevator_floor--;
            } else {
                elevator_floor++;
            }
        }

        for (int i = 0; i < MAX_FLOORS; i++) {
            if (floors[i].passengers > 0) {
                floors[i].passengers--;
            }
            printf("Floor %d: %d passengers, direction: %d\n", i, floors[i].passengers, floors[i].direction);
        }
    }

    return 0;
}