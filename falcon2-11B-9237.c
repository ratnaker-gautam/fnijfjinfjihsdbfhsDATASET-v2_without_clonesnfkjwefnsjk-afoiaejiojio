//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_ROADS 5

// Define a struct to represent a vehicle
struct Vehicle {
    int id;
    int speed;
    int road;
};

// Define a struct to represent a road
struct Road {
    int capacity;
    int vehicles;
};

// Define a function to initialize the roads and vehicles
void init(struct Road* roads, struct Vehicle* vehicles) {
    for (int i = 0; i < MAX_ROADS; i++) {
        roads[i].capacity = 100;
        roads[i].vehicles = 0;
    }

    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].speed = 10;
        vehicles[i].road = 0;
    }
}

// Define a function to simulate the traffic flow
void simulate(struct Road* roads, struct Vehicle* vehicles) {
    srand(time(NULL));

    for (int i = 0; i < MAX_ROADS; i++) {
        for (int j = 0; j < MAX_ROADS; j++) {
            if (i == j)
                continue;

            // Check if road i is full
            if (roads[i].vehicles >= roads[i].capacity)
                continue;

            // Check if road j is not full
            if (roads[j].vehicles >= roads[j].capacity)
                continue;

            // Check if vehicle j is on road j
            if (vehicles[j].road!= j)
                continue;

            // Calculate the time it takes for vehicle j to reach road i
            int time = (roads[i].capacity - roads[i].vehicles) / vehicles[j].speed;

            // Simulate the traffic flow
            if (time < 0)
                time = 0;
            else if (time > 100)
                time = 100;

            // Update the vehicle and road information
            vehicles[j].road = i;
            roads[i].vehicles++;
        }
    }
}

// Define a function to print the simulation results
void print_results(struct Road* roads, struct Vehicle* vehicles) {
    printf("Roads: ");
    for (int i = 0; i < MAX_ROADS; i++) {
        printf("%d: %d vehicles\n", i, roads[i].vehicles);
    }

    printf("Vehicles: ");
    for (int i = 0; i < MAX_VEHICLES; i++) {
        printf("%d: %d speed, on road %d\n", i, vehicles[i].speed, vehicles[i].road);
    }
}

int main() {
    struct Road roads[MAX_ROADS];
    struct Vehicle vehicles[MAX_VEHICLES];

    init(roads, vehicles);

    printf("Initial traffic flow:\n");
    print_results(roads, vehicles);

    simulate(roads, vehicles);

    printf("Simulated traffic flow:\n");
    print_results(roads, vehicles);

    return 0;
}