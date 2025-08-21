//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: energetic
// Charge up the turbines and brace for takeoff!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a blazing-fast spacecraft data structure
typedef struct Spacecraft {
    int id;             // Unique identifier
    char *name;         // Name for identification
    double speed;       // Speed in light-years per hour
    double acceleration; // Acceleration in light-years per hour squared
    int fuel_capacity;  // Fuel capacity in light-year units
    int fuel_level;     // Current fuel level in light-year units
} Spacecraft;

// Maximum number of spacecraft in our fleet
#define MAX_SPACECRAFT 100

// Global fleet of spacecraft
Spacecraft fleet[MAX_SPACECRAFT];

// Initialize the fleet with some legendary spacecraft
void init_fleet() {
    // Initialize each spacecraft with unique data
    for (int i = 0; i < MAX_SPACECRAFT; i++) {
        fleet[i].id = i;
        fleet[i].name = (char *)malloc(sizeof(char) * 32);
        sprintf(fleet[i].name, "Spacecraft-%d", i);
        fleet[i].speed = 0;
        fleet[i].acceleration = 0;
        fleet[i].fuel_capacity = rand() % 1000; // Random fuel capacity
        fleet[i].fuel_level = fleet[i].fuel_capacity; // Initially full fuel
    }
}

// Find the fastest spacecraft in the fleet
Spacecraft *find_fastest_spacecraft() {
    Spacecraft *fastest = &fleet[0]; // Assume the first one is fastest

    // Iterate through the fleet and compare speeds
    for (int i = 1; i < MAX_SPACECRAFT; i++) {
        if (fleet[i].speed > fastest->speed) {
            fastest = &fleet[i];
        }
    }

    return fastest;
}

// Launch a spacecraft with the given id
void launch_spacecraft(int id) {
    if (id < 0 || id >= MAX_SPACECRAFT) {
        fprintf(stderr, "Invalid spacecraft id: %d\n", id);
        return;
    }

    Spacecraft *spacecraft = &fleet[id];

    // Simulate launch by increasing speed and acceleration
    spacecraft->speed += 10;
    spacecraft->acceleration += 2;

    printf("Spacecraft %s launched with speed %.2lf LY/hr and acceleration %.2lf LY/hr^2\n", spacecraft->name, spacecraft->speed, spacecraft->acceleration);
}

// Accelerate a spacecraft with the given id by a given amount
void accelerate_spacecraft(int id, double amount) {
    if (id < 0 || id >= MAX_SPACECRAFT) {
        fprintf(stderr, "Invalid spacecraft id: %d\n", id);
        return;
    }

    Spacecraft *spacecraft = &fleet[id];

    // Simulate acceleration by increasing speed and acceleration
    spacecraft->speed += amount;
    spacecraft->acceleration += amount / 10;

    printf("Spacecraft %s accelerated by %.2lf LY/hr, now at speed %.2lf LY/hr and acceleration %.2lf LY/hr^2\n", spacecraft->name, amount, spacecraft->speed, spacecraft->acceleration);
}

// Refuel a spacecraft with the given id by a given amount
void refuel_spacecraft(int id, int amount) {
    if (id < 0 || id >= MAX_SPACECRAFT) {
        fprintf(stderr, "Invalid spacecraft id: %d\n", id);
        return;
    }

    Spacecraft *spacecraft = &fleet[id];

    // Simulate refueling by increasing fuel level
    spacecraft->fuel_level += amount;

    // Don't allow fuel level to exceed capacity
    if (spacecraft->fuel_level > spacecraft->fuel_capacity) {
        spacecraft->fuel_level = spacecraft->fuel_capacity;
    }

    printf("Spacecraft %s refueled by %d LY, now at fuel level %d LY\n", spacecraft->name, amount, spacecraft->fuel_level);
}

// Print the status of all spacecraft in the fleet
void print_fleet_status() {
    printf("Fleet Status:\n");
    for (int i = 0; i < MAX_SPACECRAFT; i++) {
        printf("  - Spacecraft %s: speed %.2lf LY/hr, acceleration %.2lf LY/hr^2, fuel level %d LY\n", fleet[i].name, fleet[i].speed, fleet[i].acceleration, fleet[i].fuel_level);
    }
}

// Main function to orchestrate the space mission
int main() {
    // Initialize the fleet of spacecraft
    init_fleet();

    // Find the fastest spacecraft
    Spacecraft *fastest = find_fastest_spacecraft();
    printf("The fastest spacecraft is %s with speed %.2lf LY/hr\n", fastest->name, fastest->speed);

    // Launch a spacecraft
    int launch_id = rand() % MAX_SPACECRAFT;
    launch_spacecraft(launch_id);

    // Accelerate a spacecraft
    int accelerate_id = rand() % MAX_SPACECRAFT;
    double accelerate_amount = (double)rand() / RAND_MAX * 10; // Random acceleration amount
    accelerate_spacecraft(accelerate_id, accelerate_amount);

    // Refuel a spacecraft
    int refuel_id = rand() % MAX_SPACECRAFT;
    int refuel_amount = rand() % 100; // Random refuel amount
    refuel_spacecraft(refuel_id, refuel_amount);

    // Print the status of the fleet
    print_fleet_status();

    return 0;
}