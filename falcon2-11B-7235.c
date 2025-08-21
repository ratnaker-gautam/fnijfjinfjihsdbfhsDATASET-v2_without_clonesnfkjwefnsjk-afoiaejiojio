//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int floor;
    int passengers;
} Floor;

typedef struct {
    int currentFloor;
    int destinationFloor;
    int arrived;
} Passenger;

void initializeFloors(Floor *floors, int numFloors) {
    int i;
    for (i = 0; i < numFloors; i++) {
        floors[i].floor = i;
        floors[i].passengers = 0;
    }
}

void initializePassengers(Passenger *passengers, int numPassengers) {
    int i;
    for (i = 0; i < numPassengers; i++) {
        passengers[i].currentFloor = rand() % 5;
        passengers[i].destinationFloor = rand() % 5;
        passengers[i].arrived = 0;
    }
}

void printFloors(Floor *floors, int numFloors) {
    int i;
    for (i = 0; i < numFloors; i++) {
        printf("Floor %d: %d passengers\n", i, floors[i].passengers);
    }
}

void printPassengers(Passenger *passengers, int numPassengers) {
    int i;
    for (i = 0; i < numPassengers; i++) {
        printf("Passenger %d: Current floor %d, destination floor %d, arrived %d\n", i, passengers[i].currentFloor, passengers[i].destinationFloor, passengers[i].arrived);
    }
}

int main() {
    int numFloors = 5;
    int numPassengers = 10;
    int numTrips = 1000;
    
    Floor floors[numFloors];
    Passenger passengers[numPassengers];
    
    srand(time(NULL));
    
    initializeFloors(floors, numFloors);
    initializePassengers(passengers, numPassengers);
    
    for (int i = 0; i < numTrips; i++) {
        int numPassengersArrived = 0;
        
        for (int j = 0; j < numPassengers; j++) {
            if (passengers[j].currentFloor == passengers[j].destinationFloor) {
                passengers[j].arrived = 1;
                numPassengersArrived++;
            } else {
                int currentFloor = passengers[j].currentFloor;
                int destinationFloor = passengers[j].destinationFloor;
                
                if (currentFloor > destinationFloor) {
                    if (floors[currentFloor].passengers > 0) {
                        printf("Error: Too many passengers on floor %d\n", currentFloor);
                    } else {
                        floors[destinationFloor].passengers++;
                        floors[currentFloor].passengers--;
                    }
                } else if (currentFloor < destinationFloor) {
                    if (floors[currentFloor].passengers > 0) {
                        printf("Error: Too many passengers on floor %d\n", currentFloor);
                    } else {
                        floors[destinationFloor].passengers++;
                        floors[currentFloor].passengers--;
                    }
                } else {
                    printf("Error: Invalid floor change\n");
                }
            }
        }
        
        printFloors(floors, numFloors);
        printPassengers(passengers, numPassengers);
        
        if (numPassengersArrived == numPassengers) {
            printf("All passengers have arrived at their destination\n");
            break;
        }
    }
    
    return 0;
}