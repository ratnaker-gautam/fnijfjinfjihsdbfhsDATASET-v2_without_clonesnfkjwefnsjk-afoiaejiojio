//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_FLOORS 10
#define NUM_ELEVATORS 2
#define MAX_PEOPLE 5
#define SIMULATION_TIME 60 // Simulation time in seconds

typedef struct {
    int currentFloor;
    int targetFloor;
    int occupied;
} Elevator;

typedef struct {
    int id;
    int floorRequested;
    int onBoard;
} Person;

// Function to initialize elevators
void initElevators(Elevator elevators[]) {
    for (int i = 0; i < NUM_ELEVATORS; i++) {
        elevators[i].currentFloor = 0; // Starting at ground floor
        elevators[i].targetFloor = -1; // No target yet
        elevators[i].occupied = 0;
    }
}

// Function to simulate elevator operation
void operateElevators(Elevator elevators[], Person people[], int numPeople) {
    for (int time = 0; time < SIMULATION_TIME; time++) {
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            // Check if elevator is moving
            if (elevators[i].targetFloor != -1) {
                // Move the elevator
                if (elevators[i].currentFloor < elevators[i].targetFloor) {
                    elevators[i].currentFloor++;
                } else if (elevators[i].currentFloor > elevators[i].targetFloor) {
                    elevators[i].currentFloor--;
                }

                // Arrived at target
                if (elevators[i].currentFloor == elevators[i].targetFloor) {
                    printf("Elevator %d reached floor %d\n", i + 1, elevators[i].currentFloor);
                    elevators[i].targetFloor = -1; // Reset target
                    elevators[i].occupied = 0; // Reset occupancy
                }
            } else {
                // Check for waiting people on requested floors
                for (int j = 0; j < numPeople; j++) {
                    if (people[j].onBoard == 0 && people[j].floorRequested == elevators[i].currentFloor) {
                        printf("Elevator %d picking up Person %d at floor %d\n", i + 1, people[j].id, elevators[i].currentFloor);
                        elevators[i].targetFloor = rand() % MAX_FLOORS; // Random target
                        people[j].onBoard = 1; // Mark person as on board
                        elevators[i].occupied++;
                        break;
                    }
                }
            }
        }
        // Print status
        for (int i = 0; i < NUM_ELEVATORS; i++) {
            printf("Elevator %d is on floor %d and %d people on board.\n",
                   i + 1, elevators[i].currentFloor, elevators[i].occupied);
        }
        printf("Time: %d seconds\n", time + 1);
        sleep(1);
    }
}

// Function to create random people
void createPeople(Person people[], int numPeople) {
    for (int i = 0; i < numPeople; i++) {
        people[i].id = i + 1;
        people[i].floorRequested = rand() % MAX_FLOORS; // Random floor request
        people[i].onBoard = 0; // Not on board initially
        printf("Person %d requested elevator at floor %d\n", people[i].id, people[i].floorRequested);
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator
    Elevator elevators[NUM_ELEVATORS];
    Person people[MAX_PEOPLE];

    initElevators(elevators);
    createPeople(people, MAX_PEOPLE);
    operateElevators(elevators, people, MAX_PEOPLE);

    return 0; // successful execution
}