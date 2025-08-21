//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_VEHICLES 10
#define MAX_NAME_LENGTH 20
#define TIME_LIMIT 60

typedef struct {
    char name[MAX_NAME_LENGTH];
    int speed;  // in km/h
    int battery; // in percentage
    int distance; // distance traveled in km
} Vehicle;

void initializeVehicle(Vehicle* vehicle, const char* name) {
    strncpy(vehicle->name, name, MAX_NAME_LENGTH);
    vehicle->speed = rand() % 21 + 5; // Speed between 5 and 25 km/h
    vehicle->battery = rand() % 51 + 50; // Battery between 50% and 100%
    vehicle->distance = 0;
}

void simulateRace(Vehicle vehicles[], int numVehicles) {
    int timeElapsed = 0;

    while (timeElapsed < TIME_LIMIT) {
        printf("\nTime Elapsed: %d seconds\n", timeElapsed);
        printf("Current Status of Vehicles:\n");
        
        for (int i = 0; i < numVehicles; i++) {
            if (vehicles[i].battery > 0) {
                // Update distance based on speed
                vehicles[i].distance += vehicles[i].speed / 3600; // km per second
                vehicles[i].battery -= rand() % 5; // Decrease battery randomly

                if (vehicles[i].battery < 0) {
                    vehicles[i].battery = 0; // Preventing battery from dropping below 0
                }
            }

            printf("Vehicle %s: Speed = %d km/h, Battery = %d%%, Distance = %.2f km\n",
                vehicles[i].name, vehicles[i].speed, vehicles[i].battery, vehicles[i].distance);
        }

        timeElapsed++;
        sleep(1); // Sleep for a second to simulate time passing
    }

    printf("\nRace ended after %d seconds!\n", TIME_LIMIT);
    declareWinner(vehicles, numVehicles);
}

void declareWinner(Vehicle vehicles[], int numVehicles) {
    int maxDistance = 0;
    int winnerIndex = -1;
    
    for (int i = 0; i < numVehicles; i++) {
        if (vehicles[i].distance > maxDistance) {
            maxDistance = vehicles[i].distance;
            winnerIndex = i;
        }
    }

    if (winnerIndex != -1) {
        printf("The winner is Vehicle %s with a distance of %.2f km!\n",
            vehicles[winnerIndex].name, vehicles[winnerIndex].distance);
    } else {
        printf("No vehicle finished the race.\n");
    }
}

int main() {
    srand(time(NULL));
    Vehicle vehicles[MAX_VEHICLES];
    int numVehicles;
    
    printf("Enter the number of vehicles (1 - %d): ", MAX_VEHICLES);
    scanf("%d", &numVehicles);

    if (numVehicles < 1 || numVehicles > MAX_VEHICLES) {
        printf("Invalid number of vehicles! Exiting...\n");
        return 1;
    }

    for (int i = 0; i < numVehicles; i++) {
        char vehicleName[MAX_NAME_LENGTH];
        printf("Enter the name of vehicle %d: ", i + 1);
        scanf("%s", vehicleName);
        initializeVehicle(&vehicles[i], vehicleName);
    }

    simulateRace(vehicles, numVehicles);

    return 0;
}