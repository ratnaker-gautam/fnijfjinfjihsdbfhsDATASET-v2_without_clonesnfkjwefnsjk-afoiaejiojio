//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_VEHICLES 20
#define GREEN_LIGHT_DURATION 5
#define RED_LIGHT_DURATION 5

typedef enum { RED, GREEN } TrafficLightState;

typedef struct {
    int id;
    int waiting_time;
} Vehicle;

void generate_vehicles(Vehicle vehicles[], int *count) {
    *count = rand() % MAX_VEHICLES + 1; // Generate 1 to MAX_VEHICLES vehicles
    for (int i = 0; i < *count; i++) {
        vehicles[i].id = i + 1; // Vehicle IDs starting from 1
        vehicles[i].waiting_time = 0;
    }
}

void display_traffic_light(TrafficLightState state) {
    if (state == GREEN) {
        printf("Traffic Light: GREEN! Vehicles can go!\n");
    } else {
        printf("Traffic Light: RED! Vehicles must stop!\n");
    }
}

void simulate_traffic_light() {
    TrafficLightState light_state = GREEN;

    Vehicle vehicles[MAX_VEHICLES];
    int vehicle_count;

    while (1) {
        generate_vehicles(vehicles, &vehicle_count);
        
        if (light_state == GREEN) {
            display_traffic_light(light_state);
            printf("Vehicles are passing...\n");

            for (int i = 0; i < vehicle_count; i++) {
                printf("Vehicle %d passing through the intersection.\n", vehicles[i].id);
                // Simulate some passing time
                sleep(1);
            }

            light_state = RED; // Change light to red
        } else {
            display_traffic_light(light_state);
            printf("Vehicles are waiting...\n");

            for (int i = 0; i < vehicle_count; i++) {
                vehicles[i].waiting_time++;
                printf("Vehicle %d is waiting for %d seconds.\n", vehicles[i].id, vehicles[i].waiting_time);
            }

            // Simulate waiting time
            sleep(1);
            if (vehicles[0].waiting_time >= RED_LIGHT_DURATION) {
                light_state = GREEN; // Change light to green after waiting
            }
        }

        // Introduce some realism with random intervals
        sleep(rand() % (GREEN_LIGHT_DURATION + RED_LIGHT_DURATION) + 1);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    printf("Welcome to the Traffic Flow Simulation!\n");
    simulate_traffic_light(); // Start the simulation
    
    return 0;
}