//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_VEHICLES 5
#define NUM_CYCLES 20

typedef struct {
    int x;
    int y;
} Vehicle;

typedef enum {
    RED,
    GREEN
} TrafficLight;

void initialize_vehicles(Vehicle vehicles[], int num_vehicles) {
    for (int i = 0; i < num_vehicles; i++) {
        vehicles[i].x = rand() % WIDTH;
        vehicles[i].y = rand() % HEIGHT;
    }
}

void print_grid(Vehicle vehicles[], int num_vehicles, TrafficLight light) {
    char grid[HEIGHT][WIDTH] = { '.' };
    
    // Mark vehicles on the grid
    for (int i = 0; i < num_vehicles; i++) {
        grid[vehicles[i].y][vehicles[i].x] = 'V';
    }
    
    // Print traffic light status
    printf("Traffic Light: %s\n", light == RED ? "RED" : "GREEN");
    
    // Print the grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", grid[y][x]);
        }
        printf("\n");
    }
    printf("\n");
}

void move_vehicles(Vehicle vehicles[], int num_vehicles, TrafficLight light) {
    for (int i = 0; i < num_vehicles; i++) {
        if (light == GREEN) {
            vehicles[i].x = (vehicles[i].x + 1) % WIDTH; // Move right
            vehicles[i].y = (vehicles[i].y + 1) % HEIGHT; // Move down
        }
    }
}

void simulate_traffic_flow() {
    Vehicle vehicles[NUM_VEHICLES];
    TrafficLight light = GREEN;

    srand(time(NULL));
    initialize_vehicles(vehicles, NUM_VEHICLES);

    for (int cycle = 0; cycle < NUM_CYCLES; cycle++) {
        system("clear"); // Clear the console for a fresh output
        print_grid(vehicles, NUM_VEHICLES, light);
        move_vehicles(vehicles, NUM_VEHICLES, light);

        // Alternate the traffic light every 5 cycles
        if (cycle % 5 == 0) {
            light = (light == RED) ? GREEN : RED;
        }

        sleep(1); // Let the simulation pause for a second
    }
}

int main() {
    printf("Welcome to the Traffic Flow Simulation!\n");
    printf("Press Ctrl+C to exit...\n\n");
    simulate_traffic_flow();
    return 0;
}