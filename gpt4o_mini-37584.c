//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 10
#define TIME_INTERVAL 2 // in seconds

typedef enum { RED, GREEN } TrafficLight;
typedef struct {
    int id;
    char direction; // N, S, E, W
} Vehicle;

void change_traffic_light(TrafficLight *light) {
    *light = (*light == RED) ? GREEN : RED;
}

void print_traffic_status(TrafficLight light, Vehicle vehicles[], int count) {
    printf("Traffic Light: %s\n", light == RED ? "RED" : "GREEN");
    printf("Vehicles in the intersection:\n");
    for (int i = 0; i < count; i++) {
        printf("Vehicle ID: %d, Direction: %c\n", vehicles[i].id, vehicles[i].direction);
    }
    printf("\n");
}

void simulate_traffic_flow() {
    TrafficLight light = RED;
    Vehicle vehicles[MAX_VEHICLES];
    int vehicle_count = 0;

    srand(time(NULL)); // Seeding random number generator

    while (1) {
        // Change traffic light
        change_traffic_light(&light);

        // Clear vehicles from intersection if red light
        if (light == RED) {
            vehicle_count = 0; // No vehicles allowed during red light
        } else {
            // Allow new vehicles to enter the intersection
            if (vehicle_count < MAX_VEHICLES) {
                Vehicle new_vehicle;
                new_vehicle.id = vehicle_count + 1;
                char directions[] = {'N', 'S', 'E', 'W'};
                new_vehicle.direction = directions[rand() % 4]; // Random direction
                vehicles[vehicle_count++] = new_vehicle;
            }
        }

        // Print status of traffic light and vehicles in the intersection
        print_traffic_status(light, vehicles, vehicle_count);
        
        // Sleep for a defined time interval to simulate real time
        sleep(TIME_INTERVAL);
    }
}

int main() {
    printf("Traffic Flow Simulation started!\n");
    simulate_traffic_flow();
    return 0;
}