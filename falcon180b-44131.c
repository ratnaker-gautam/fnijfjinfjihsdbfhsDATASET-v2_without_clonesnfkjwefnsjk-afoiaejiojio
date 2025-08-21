//Falcon-180B DATASET v1.0 Category: Elevator Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 20

typedef struct {
    int floor;
    int destination;
} passenger;

typedef struct {
    int current_floor;
    int direction;
    int num_passengers;
} elevator;

int main() {
    srand(time(NULL));

    elevator e;
    e.current_floor = 1;
    e.direction = 1;
    e.num_passengers = 0;

    passenger p[MAX_PASSENGERS];
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        p[i].floor = rand() % MAX_FLOORS + 1;
        p[i].destination = rand() % MAX_FLOORS + 1;
    }

    int run = 1;
    while (run) {
        system("clear");
        printf("Current Floor: %d\n", e.current_floor);
        printf("Direction: %s\n", e.direction == 1? "Up" : "Down");
        printf("Passengers:\n");

        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (p[i].floor == e.current_floor && p[i].destination == e.current_floor) {
                p[i].floor = -1;
            }
            if (p[i].floor!= -1) {
                printf("P%d: Floor %d -> Floor %d\n", i + 1, p[i].floor, p[i].destination);
            }
        }

        char input[10];
        printf("Enter command (up/down/stop): ");
        scanf("%s", input);

        if (strcmp(input, "up") == 0) {
            e.direction = 1;
        } else if (strcmp(input, "down") == 0) {
            e.direction = -1;
        } else if (strcmp(input, "stop") == 0) {
            run = 0;
        }
    }

    return 0;
}