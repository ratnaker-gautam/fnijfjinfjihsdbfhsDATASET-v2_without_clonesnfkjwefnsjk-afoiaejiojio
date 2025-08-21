//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: complete
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_FLOORS 5
#define MAX_PASSENGERS 10

typedef struct Passenger {
    char name[20];
    int floor;
    int destination;
} Passenger;

void simulate_elevator(Passenger passengers[]) {
    int current_floor = 1;
    int destination_queue[MAX_FLOORS] = {0};

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].destination = rand() % MAX_FLOORS;
        destination_queue[passengers[i].destination]++;
    }

    for (int i = 0; i < MAX_FLOORS; i++) {
        if (destination_queue[i] > 0) {
            current_floor = i + 1;
            destination_queue[i]--;
        }
    }

    printf("Current floor: %d\n", current_floor);
    printf("Passengers on floor: ");
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (passengers[i].floor == current_floor) {
            printf("%s ", passengers[i].name);
        }
    }
    printf("\n");
}

int main() {
    Passenger passengers[MAX_PASSENGERS];

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].name[0] = 'A' + i;
        passengers[i].floor = rand() % MAX_FLOORS;
    }

    simulate_elevator(passengers);

    return 0;
}