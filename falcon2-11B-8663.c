//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FLOORS 5
#define MAX_PASSENGERS 10
#define MAX_ELEVATORS 2

typedef struct {
    int floor;
    int passengers;
} Passenger;

typedef struct {
    int floor;
    int passengers;
} Elevator;

Passenger passengers[MAX_PASSENGERS];
Elevator elevators[MAX_ELEVATORS];

int main(void) {
    srand(time(0));
    int floors[NUM_FLOORS] = {0, 1, 2, 3, 4};
    int passengers_per_floor[NUM_FLOORS] = {0, 5, 10, 5, 0};

    int i, j;
    for (i = 0; i < NUM_FLOORS; i++) {
        for (j = 0; j < passengers_per_floor[i]; j++) {
            passengers[j].floor = i;
            passengers[j].passengers = rand() % MAX_PASSENGERS;
        }
    }

    for (i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].floor = rand() % NUM_FLOORS;
        elevators[i].passengers = rand() % MAX_PASSENGERS;
    }

    int num_passengers = 0;
    int num_elevators = 0;
    int floor = 0;
    int elevator = 0;
    int direction = 1;

    while (1) {
        for (i = 0; i < NUM_FLOORS; i++) {
            printf("Floor %d: ", i + 1);
            for (j = 0; j < MAX_PASSENGERS; j++) {
                printf("%d ", passengers[j].floor);
            }
            printf("\n");
        }

        for (i = 0; i < MAX_ELEVATORS; i++) {
            printf("Elevator %d: ", i + 1);
            printf("%d\n", elevators[i].floor);
        }

        printf("Current floor: %d\n", floor);

        if (num_passengers == 0 && num_elevators == 0) {
            break;
        }

        int min_passengers = 9999;
        int min_elevator = -1;
        int min_passenger = -1;

        for (i = 0; i < MAX_ELEVATORS; i++) {
            if (elevators[i].passengers == 0) {
                min_passengers = elevators[i].passengers;
                min_elevator = i;
                min_passenger = 0;
            } else if (elevators[i].passengers < min_passengers) {
                min_passengers = elevators[i].passengers;
                min_elevator = i;
                min_passenger = 0;
            }
        }

        if (min_passenger >= 0) {
            passengers[min_passenger].passengers--;
            elevators[min_elevator].passengers++;

            if (elevators[min_elevator].passengers == MAX_PASSENGERS) {
                floor = elevators[min_elevator].floor;
                direction = 1;
            } else if (elevators[min_elevator].passengers == 0) {
                floor = 0;
                direction = 0;
            } else {
                floor = (elevators[min_elevator].floor + direction) % NUM_FLOORS;
                direction = -direction;
            }

            num_passengers--;
            num_elevators++;
        } else {
            int max_passenger = -1;
            int max_passengers = -1;
            int max_floor = -1;
            int max_elevator = -1;

            for (i = 0; i < MAX_PASSENGERS; i++) {
                if (passengers[i].passengers > max_passengers) {
                    max_passengers = passengers[i].passengers;
                    max_passenger = i;
                    max_floor = passengers[i].floor;
                    max_elevator = -1;
                } else if (passengers[i].passengers == max_passengers && passengers[i].floor > max_floor) {
                    max_passengers = passengers[i].passengers;
                    max_passenger = i;
                    max_floor = passengers[i].floor;
                    max_elevator = -1;
                } else if (passengers[i].passengers == max_passengers && passengers[i].floor == max_floor && passengers[i].passengers < passengers[max_passenger].passengers) {
                    max_passengers = passengers[i].passengers;
                    max_passenger = i;
                    max_floor = passengers[i].floor;
                    max_elevator = -1;
                }
            }

            if (max_passenger >= 0) {
                passengers[max_passenger].passengers--;
                elevators[max_elevator].passengers++;

                if (elevators[max_elevator].passengers == MAX_PASSENGERS) {
                    floor = elevators[max_elevator].floor;
                    direction = 1;
                } else if (elevators[max_elevator].passengers == 0) {
                    floor = 0;
                    direction = 0;
                } else {
                    floor = (elevators[max_elevator].floor + direction) % NUM_FLOORS;
                    direction = -direction;
                }

                num_passengers--;
                num_elevators++;
            } else {
                int min_floor = 9999;
                int min_elevator = -1;
                int min_passenger = -1;

                for (i = 0; i < NUM_FLOORS; i++) {
                    if (floors[i] < min_floor) {
                        min_floor = floors[i];
                        min_elevator = -1;
                        min_passenger = -1;
                    } else if (floors[i] == min_floor && passengers[i].passengers < passengers[min_passenger].passengers) {
                        min_floor = floors[i];
                        min_elevator = -1;
                        min_passenger = -1;
                    } else if (floors[i] == min_floor && passengers[i].passengers == passengers[min_passenger].passengers && passengers[i].floor < passengers[min_passenger].floor) {
                        min_floor = floors[i];
                        min_elevator = -1;
                        min_passenger = -1;
                    } else if (floors[i] == min_floor && passengers[i].passengers == passengers[min_passenger].passengers && passengers[i].floor == passengers[min_passenger].floor && passengers[i].passengers < passengers[min_passenger].passengers) {
                        min_floor = floors[i];
                        min_elevator = -1;
                        min_passenger = -1;
                    }
                }

                if (min_passenger >= 0) {
                    passengers[min_passenger].passengers--;
                    elevators[min_elevator].passengers++;

                    if (elevators[min_elevator].passengers == MAX_PASSENGERS) {
                        floor = elevators[min_elevator].floor;
                        direction = 1;
                    } else if (elevators[min_elevator].passengers == 0) {
                        floor = 0;
                        direction = 0;
                    } else {
                        floor = (elevators[min_elevator].floor + direction) % NUM_FLOORS;
                        direction = -direction;
                    }

                    num_passengers--;
                    num_elevators++;
                }
            }
        }

        printf("Moving to floor %d\n", floor);

        for (i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i].passengers > 0) {
                printf("Passenger %d to floor %d\n", i + 1, passengers[i].floor);
            }
        }

        for (i = 0; i < MAX_ELEVATORS; i++) {
            if (elevators[i].passengers > 0) {
                printf("Elevator %d to floor %d\n", i + 1, elevators[i].floor);
            }
        }

        printf("-----------------------------\n");
    }

    return 0;
}