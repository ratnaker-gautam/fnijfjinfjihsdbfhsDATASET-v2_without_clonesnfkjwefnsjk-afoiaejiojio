//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_VEHICLES 20
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float speed; // in mph
    float battery_life; // in percentage
    float distance_travelled; // in miles
} RC_Vehicle;

void initialize_vehicle(RC_Vehicle* vehicle, const char* name) {
    strncpy(vehicle->name, name, MAX_NAME_LENGTH);
    vehicle->speed = (float)(rand() % 20 + 1); // random speed between 1 to 20 mph
    vehicle->battery_life = (float)(rand() % 100 + 1); // random battery life 1 to 100%
    vehicle->distance_travelled = 0.0;
}

void drive_vehicle(RC_Vehicle* vehicle) {
    float time = (float)(rand() % 10 + 1); // random time between 1 to 10 hours
    float distance = vehicle->speed * time; // distance = speed * time
    vehicle->distance_travelled += distance;
    vehicle->battery_life -= (time * 5); // assuming battery life decreases 5% per hour
    if (vehicle->battery_life < 0) {
        vehicle->battery_life = 0;
    }
}

void display_vehicle_stats(const RC_Vehicle* vehicle) {
    printf("Vehicle Name: %s\n", vehicle->name);
    printf("Speed: %.2f mph\n", vehicle->speed);
    printf("Battery Life: %.2f%%\n", vehicle->battery_life);
    printf("Distance Travelled: %.2f miles\n", vehicle->distance_travelled);
    printf("--------------------------------\n");
}

int main() {
    srand(time(0)); // Seed for random number generation

    RC_Vehicle vehicles[MAX_VEHICLES];
    const char* vehicle_names[MAX_VEHICLES] = {
        "RC Car 1", "RC Car 2", "RC Helicopter 1", "RC Boat 1", 
        "RC Truck 1", "RC Truck 2", "RC Car 3", "RC Helicopter 2",
        "RC Boat 2", "RC Truck 3", "RC Car 4", "RC Drone 1",
        "RC Drone 2", "RC Boat 3", "RC Car 5", "RC Helicopter 3",
        "RC Airplane 1", "RC Airplane 2", "RC Drone 3", "RC Boat 4"
    };

    // Initialize vehicles
    for (int i = 0; i < MAX_VEHICLES; i++) {
        initialize_vehicle(&vehicles[i], vehicle_names[i]);
    }

    // Simulation loop
    for (int round = 0; round < 5; round++) { // 5 rounds of simulation
        printf("Round %d:\n", round + 1);
        for (int i = 0; i < MAX_VEHICLES; i++) {
            if (vehicles[i].battery_life > 0) {
                drive_vehicle(&vehicles[i]);
            }
            display_vehicle_stats(&vehicles[i]);
        }
        printf("================================\n");
        // Pause for readability (not blocking in a terminal)
        sleep(1);
    }

    // Summary of simulation
    printf("Simulation Summary:\n");
    int operational_vehicles = 0;
    float total_distance = 0.0;

    for (int i = 0; i < MAX_VEHICLES; i++) {
        if (vehicles[i].battery_life > 0) {
            operational_vehicles++;
            total_distance += vehicles[i].distance_travelled;
        }
    }

    printf("Total Operational Vehicles: %d\n", operational_vehicles);
    printf("Total Distance Travelled by Operational Vehicles: %.2f miles\n", total_distance);
    printf("Average Distance Travelled: %.2f miles\n", operational_vehicles > 0 ? total_distance / operational_vehicles : 0.0);

    return 0;
}