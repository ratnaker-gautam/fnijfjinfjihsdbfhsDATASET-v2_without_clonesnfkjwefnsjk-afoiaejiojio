//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 10
#define MAX_ROUTES 3
#define TIME_INTERVAL 1

typedef enum {
    NOTHING,
    CART,
    HORSE
} VehicleType;

typedef struct {
    VehicleType type;
    int speed; // Speed of vehicle
    int position; // Current position on the road
} Vehicle;

typedef struct {
    int length; // Length of the road
    Vehicle vehicles[MAX_VEHICLES]; // Vehicles on the road
    int vehicle_count; // Current number of vehicles
} Road;

// Function to initialize the road
void initialize_road(Road *road, int length) {
    road->length = length;
    road->vehicle_count = 0;
}

// Function to add a vehicle to the road
void add_vehicle(Road *road, VehicleType type) {
    if (road->vehicle_count < MAX_VEHICLES) {
        Vehicle new_vehicle;
        new_vehicle.type = type;
        new_vehicle.speed = (type == CART) ? 2 : 4; // Cart speed is slower
        new_vehicle.position = 0; // Start at position 0
        
        road->vehicles[road->vehicle_count] = new_vehicle;
        road->vehicle_count++;
    } else {
        printf("Alas! The road is full. A valiant knight must wait.\n");
    }
}

// Function to update vehicle positions
void update_vehicles(Road *road) {
    for (int i = 0; i < road->vehicle_count; i++) {
        road->vehicles[i].position += road->vehicles[i].speed;

        if (road->vehicles[i].position >= road->length) {
            printf("A %s has journeyed off the road!\n",
                   road->vehicles[i].type == CART ? "cart" : "horse");
            
            // Remove vehicle by shifting
            for (int j = i; j < road->vehicle_count - 1; j++) {
                road->vehicles[j] = road->vehicles[j + 1];
            }
            road->vehicle_count--; // Decrease vehicle count
            i--; // Adjust index as we have removed a vehicle
        }
    }
}

// Function to display the state of the road
void display_road(Road *road) {
    printf("\nCurrent state of the road:\n");
    for (int i = 0; i < road->length; i++) {
        int found = 0;
        for (int j = 0; j < road->vehicle_count; j++) {
            if (road->vehicles[j].position == i) {
                found = 1;
                printf("%s ", (road->vehicles[j].type == CART) ? "C" : "H");
            }
        }
        if (!found) {
            printf(". "); // Empty space
        }
    }
    printf("\n");
}

// Function to simulate the journey
void simulate_journey(Road *road) {
    for (int time = 0; time < 10; time++) { // Simulate for 10 time intervals
        printf("Time: %d\n", time);
        update_vehicles(road);
        display_road(road);
        sleep(TIME_INTERVAL);
    }
}

// Main function
int main() {
    Road road;
    initialize_road(&road, 20); // Create a road of length 20

    // Adding vehicles
    add_vehicle(&road, CART);
    add_vehicle(&road, HORSE);
    add_vehicle(&road, CART);
    add_vehicle(&road, HORSE);
    add_vehicle(&road, CART);

    // Simulate the journey
    simulate_journey(&road);

    return 0;
}