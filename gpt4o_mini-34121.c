//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <time.h>

#define NUM_BUILDINGS 10
#define CITY_NAME "Neo-Tokyo"
#define MAX_GRAVITY 9.8
#define MIN_GRAVITY 1.0

typedef struct {
    char name[50];
    float height; // in meters
    float gravity; // in m/s²
} Building;

void initialize_buildings(Building buildings[]) {
    const char *building_names[] = {
        "CyberSpire", "Tech Dome", "Data Vault", "Bio Lab", 
        "Quantum Tower", "Nexus Monolith", "Holo Hive", 
        "Elysium Stack", "Mecha Fortress", "Vortex Citadel"
    };
    
    for (int i = 0; i < NUM_BUILDINGS; i++) {
        strcpy(buildings[i].name, building_names[i]);
        buildings[i].height = rand() % 200 + 50; // heights between 50 and 250 meters
        buildings[i].gravity = (rand() % 100) / 10.0 + MIN_GRAVITY; // gravity between 1.0 and 10.0 m/s²
    }
}

void display_buildings(Building buildings[]) {
    printf("\n--- Welcome to %s ---\n", CITY_NAME);
    printf("Building Name\tHeight (m)\tGravity (m/s²)\n");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < NUM_BUILDINGS; i++) {
        printf("%s\t\t%.2f\t\t%.2f\n", buildings[i].name, buildings[i].height, buildings[i].gravity);
    }
}

void update_gravity(Building buildings[]) {
    for (int i = 0; i < NUM_BUILDINGS; i++) {
        // Simulate environmental factors affecting gravity
        float chaos_factor = ((rand() % 20) - 10) / 10.0; // -1.0 to +1.0
        buildings[i].gravity += chaos_factor;
        
        // Ensure gravity remains in bounds
        if (buildings[i].gravity < MIN_GRAVITY) {
            buildings[i].gravity = MIN_GRAVITY;
        } else if (buildings[i].gravity > MAX_GRAVITY) {
            buildings[i].gravity = MAX_GRAVITY;
        }
    }
}

void simulate() {
    Building buildings[NUM_BUILDINGS];
    srand(time(NULL)); // seed the random number generator
    
    initialize_buildings(buildings);
    
    while(1) {
        display_buildings(buildings);
        update_gravity(buildings);
        
        printf("\nMonitoring the city... Next update in 3 seconds...\n");
        sleep(3);
    }
}

int main() {
    printf("Launching Neo-Tokyo Gravity Simulation...\n");
    simulate();
    return 0;
}