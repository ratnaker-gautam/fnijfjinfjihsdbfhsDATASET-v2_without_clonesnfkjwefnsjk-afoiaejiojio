//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 10

typedef struct {
    int id;
    const char *type; // car, bus, bike, etc.
} Vehicle;

typedef struct {
    Vehicle vehicles[MAX_VEHICLES];
    int count;
} Intersection;

void initializeIntersection(Intersection *intersection) {
    intersection->count = 0;
}

void addVehicle(Intersection *intersection, const char *type) {
    if (intersection->count < MAX_VEHICLES) {
        Vehicle newVehicle;
        newVehicle.id = intersection->count + 1;
        newVehicle.type = type;
        intersection->vehicles[intersection->count] = newVehicle;
        intersection->count++;
    } else {
        printf("Intersection is at maximum capacity!\n");
    }
}

void removeVehicle(Intersection *intersection) {
    if (intersection->count > 0) {
        printf("Vehicle %d (%s) is leaving the intersection!\n", intersection->vehicles[0].id, intersection->vehicles[0].type);
        for (int i = 0; i < intersection->count - 1; i++) {
            intersection->vehicles[i] = intersection->vehicles[i + 1];
        }
        intersection->count--;
    } else {
        printf("No vehicles are currently in the intersection.\n");
    }
}

void displayVehicles(Intersection *intersection) {
    printf("Current vehicles in the intersection:\n");
    for (int i = 0; i < intersection->count; i++) {
        printf("Vehicle ID: %d, Type: %s\n", intersection->vehicles[i].id, intersection->vehicles[i].type);
    }
}

const char* getRandomVehicleType() {
    const char *types[] = {"Car", "Bus", "Bike", "Truck", "Van"};
    return types[rand() % 5];
}

void simulateTrafficFlow() {
    Intersection intersection;
    initializeIntersection(&intersection);

    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        if (rand() % 2) { // Randomly decide to add a vehicle
            addVehicle(&intersection, getRandomVehicleType());
            printf("A new %s has entered the intersection!\n", intersection.vehicles[intersection.count - 1].type);
        } else {
            removeVehicle(&intersection);
        }

        displayVehicles(&intersection);
        printf("----------------------\n");
        sleep(1); // Add a delay to simulate time passing
    }
}

int main() {
    printf("Welcome to the Traffic Flow Simulation!\n");
    printf("Buckle up as vehicles zoom in and out of the intersection...\n\n");
    simulateTrafficFlow();
    printf("Simulation finished.\nDrive safe!\n");
    return 0;
}