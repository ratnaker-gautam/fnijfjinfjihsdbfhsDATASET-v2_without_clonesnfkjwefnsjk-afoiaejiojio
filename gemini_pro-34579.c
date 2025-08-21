//GEMINI-pro DATASET v1.0 Category: Elevator Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_ELEVATORS 3
#define MAX_PASSENGERS 100

typedef struct {
    int floor;
    int destination;
    int status; // 0 = waiting, 1 = going up, 2 = going down
} passenger_t;

typedef struct {
    int floor;
    int direction; // 0 = up, 1 = down
    int passengers[MAX_PASSENGERS];
    int num_passengers;
} elevator_t;

// Global variables
int num_floors = 5;
int num_elevators = 2;
int num_passengers = 0;
passenger_t passengers[MAX_PASSENGERS];
elevator_t elevators[MAX_ELEVATORS];

// Function prototypes
void initialize();
void update();
void render();

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the simulation
    initialize();

    // Main game loop
    while (1) {
        // Update the simulation
        update();

        // Render the simulation
        render();
    }

    return 0;
}

void initialize() {
    // Create the floors
    for (int i = 0; i < num_floors; i++) {
        // Create the passengers
        for (int j = 0; j < MAX_PASSENGERS; j++) {
            passengers[num_passengers].floor = rand() % num_floors;
            passengers[num_passengers].destination = rand() % num_floors;
            passengers[num_passengers].status = 0;
            num_passengers++;
        }
    }

    // Create the elevators
    for (int i = 0; i < num_elevators; i++) {
        elevators[i].floor = 0;
        elevators[i].direction = 0;
        elevators[i].num_passengers = 0;
    }
}

void update() {
    // Update the passengers
    for (int i = 0; i < num_passengers; i++) {
        // If the passenger is waiting, check if an elevator is nearby
        if (passengers[i].status == 0) {
            for (int j = 0; j < num_elevators; j++) {
                if (elevators[j].floor == passengers[i].floor) {
                    // Add the passenger to the elevator
                    elevators[j].passengers[elevators[j].num_passengers] = i;
                    elevators[j].num_passengers++;

                    // Set the passenger's status to "going up" or "going down"
                    if (passengers[i].destination > passengers[i].floor) {
                        passengers[i].status = 1;
                    } else {
                        passengers[i].status = 2;
                    }

                    break;
                }
            }
        }

        // If the passenger is going up, check if they have reached their destination
        if (passengers[i].status == 1) {
            if (passengers[i].floor == passengers[i].destination) {
                // Remove the passenger from the elevator
                for (int j = 0; j < num_elevators; j++) {
                    for (int k = 0; k < elevators[j].num_passengers; k++) {
                        if (elevators[j].passengers[k] == i) {
                            elevators[j].passengers[k] = elevators[j].passengers[elevators[j].num_passengers - 1];
                            elevators[j].num_passengers--;
                            break;
                        }
                    }
                }

                // Set the passenger's status to "waiting"
                passengers[i].status = 0;
            }
        }

        // If the passenger is going down, check if they have reached their destination
        if (passengers[i].status == 2) {
            if (passengers[i].floor == passengers[i].destination) {
                // Remove the passenger from the elevator
                for (int j = 0; j < num_elevators; j++) {
                    for (int k = 0; k < elevators[j].num_passengers; k++) {
                        if (elevators[j].passengers[k] == i) {
                            elevators[j].passengers[k] = elevators[j].passengers[elevators[j].num_passengers - 1];
                            elevators[j].num_passengers--;
                            break;
                        }
                    }
                }

                // Set the passenger's status to "waiting"
                passengers[i].status = 0;
            }
        }
    }

    // Update the elevators
    for (int i = 0; i < num_elevators; i++) {
        // If the elevator is going up, check if it has reached the top floor
        if (elevators[i].direction == 0) {
            if (elevators[i].floor == num_floors - 1) {
                // Reverse the elevator's direction
                elevators[i].direction = 1;
            }
        }

        // If the elevator is going down, check if it has reached the bottom floor
        if (elevators[i].direction == 1) {
            if (elevators[i].floor == 0) {
                // Reverse the elevator's direction
                elevators[i].direction = 0;
            }
        }

        // Move the elevator up or down one floor
        if (elevators[i].direction == 0) {
            elevators[i].floor++;
        } else {
            elevators[i].floor--;
        }
    }
}

void render() {
    // Clear the screen
    system("clear");

    // Draw the floors
    for (int i = num_floors - 1; i >= 0; i--) {
        printf("%d ", i);

        // Draw the passengers
        for (int j = 0; j < num_passengers; j++) {
            if (passengers[j].floor == i) {
                printf("P");
            } else {
                printf(" ");
            }
        }

        // Draw the elevators
        for (int k = 0; k < num_elevators; k++) {
            if (elevators[k].floor == i) {
                printf("E");
            } else {
                printf(" ");
            }
        }

        printf("\n");
    }

    // Draw the ground floor
    printf(" 0");

    // Draw the passengers
    for (int i = 0; i < num_passengers; i++) {
        if (passengers[i].floor == 0) {
            printf("P");
        } else {
            printf(" ");
        }
    }

    // Draw the elevators
    for (int i = 0; i < num_elevators; i++) {
        if (elevators[i].floor == 0) {
            printf("E");
        } else {
            printf(" ");
        }
    }

    printf("\n");
}