//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_VEHICLES 20
#define MAX_DURATION 10

typedef struct Vehicle {
    int id;
    char type[10]; // "Car" or "Truck"
} Vehicle;

typedef struct TrafficFlow {
    Vehicle vehicles[MAX_VEHICLES];
    int count;
} TrafficFlow;

void initializeTrafficFlow(TrafficFlow *flow) {
    flow->count = 0;
}

void addVehicle(TrafficFlow *flow, int id, const char *type) {
    if (flow->count < MAX_VEHICLES) {
        flow->vehicles[flow->count].id = id;
        snprintf(flow->vehicles[flow->count].type, sizeof(flow->vehicles[flow->count].type), "%s", type);
        flow->count++;
        printf("Vehicle %d (%s) has entered the traffic flow.\n", id, type);
    } else {
        printf("Traffic flow is at maximum capacity. Vehicle %d (%s) cannot enter.\n", id, type);
    }
}

void removeVehicle(TrafficFlow *flow) {
    if (flow->count > 0) {
        flow->count--;
        printf("Vehicle %d has left the traffic flow.\n", flow->vehicles[flow->count].id);
    } else {
        printf("No vehicles to remove from the traffic flow.\n");
    }
}

void simulateTrafficFlow() {
    TrafficFlow flow;
    initializeTrafficFlow(&flow);
    
    srand(time(NULL));
    
    int duration = MAX_DURATION;
    for (int t = 0; t < duration; t++) {
        printf("\n--- Time: %d seconds ---\n", t);
        
        // Randomly decide to add between 1-3 vehicles
        int vehiclesToAdd = rand() % 3 + 1;
        for (int i = 0; i < vehiclesToAdd; i++) {
            int vehicleId = rand() % 100 + 1;
            const char *vehicleType = (rand() % 2) ? "Car" : "Truck";
            addVehicle(&flow, vehicleId, vehicleType);
        }

        // Randomly decide to remove a vehicle
        if (rand() % 2) {
            removeVehicle(&flow);
        }

        // Print the current state of the traffic flow
        printf("Current number of vehicles in traffic flow: %d\n", flow.count);
        
        sleep(1); // Pause for 1 second to simulate real-time flow
    }
    
    printf("\nSimulation ended. Total vehicles processed: %d\n", flow.count);
}

int main() {
    simulateTrafficFlow();
    return 0;
}