//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: ultraprecise
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FLOORS 25
#define ELEVATORS 3
#define MAX_PASSENGERS 10

typedef struct {
    int floor;
    bool is_up;
    int num_passengers;
} Elevator;

typedef struct {
    int floor;
    bool is_up;
} Passenger;

Elevator elevators[ELEVATORS];
Passenger passengers[MAX_PASSENGERS];
int num_passengers = 0;

void add_passenger(int floor, bool is_up) {
    passengers[num_passengers].floor = floor;
    passengers[num_passengers].is_up = is_up;
    num_passengers++;
}

int find_closest_elevator(int floor, bool is_up) {
    int closest_elevator = -1;
    int closest_distance = FLOORS;

    for (int i = 0; i < ELEVATORS; i++) {
        int distance = abs(elevators[i].floor - floor);

        if (elevators[i].is_up == is_up && distance < closest_distance) {
            closest_elevator = i;
            closest_distance = distance;
        }
    }

    return closest_elevator;
}

void move_elevators() {
    for (int i = 0; i < ELEVATORS; i++) {
        if (elevators[i].num_passengers > 0) {
            if (elevators[i].floor == passengers[elevators[i].num_passengers - 1].floor) {
                elevators[i].num_passengers--;
            } else if (elevators[i].is_up != passengers[elevators[i].num_passengers - 1].is_up) {
                elevators[i].is_up = !elevators[i].is_up;
            } else if (elevators[i].is_up) {
                elevators[i].floor++;
            } else {
                elevators[i].floor--;
            }
        } else {
            int closest_passenger = -1;
            int closest_distance = FLOORS;

            for (int j = 0; j < num_passengers; j++) {
                int distance = abs(elevators[i].floor - passengers[j].floor);

                if (elevators[i].is_up == passengers[j].is_up && distance < closest_distance) {
                    closest_passenger = j;
                    closest_distance = distance;
                }
            }

            if (closest_passenger != -1) {
                elevators[i].num_passengers++;
                elevators[i].floor = passengers[closest_passenger].floor;
            }
        }
    }
}

void print_state() {
    for (int i = FLOORS - 1; i >= 0; i--) {
        printf("%d: ", i);

        for (int j = 0; j < ELEVATORS; j++) {
            if (elevators[j].floor == i) {
                printf("E%d(%d) ", j, elevators[j].num_passengers);
            } else {
                printf("   ");
            }
        }

        for (int j = 0; j < num_passengers; j++) {
            if (passengers[j].floor == i) {
                printf("P%d(%s) ", j, passengers[j].is_up ? "up" : "down");
            }
        }

        printf("\n");
    }

    printf("\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].is_up = false;
        elevators[i].num_passengers = 0;
    }

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        int floor = rand() % FLOORS;
        bool is_up = rand() % 2;

        add_passenger(floor, is_up);
    }

    while (num_passengers > 0) {
        move_elevators();
        print_state();
    }

    return 0;
}