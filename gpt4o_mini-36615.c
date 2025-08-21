//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_NAME_LENGTH 20
#define MAX_VEHICLES 3

typedef enum { FALSE, TRUE } boolean;

typedef struct {
    char name[MAX_NAME_LENGTH];
    float distance_from_earth; // in light-years
    boolean has_life;
} Planet;

typedef struct {
    char type[MAX_NAME_LENGTH];
    float speed; // in km/h
    float fuel; // in liters
} Vehicle;

typedef struct {
    Planet planets[MAX_PLANETS];
    Vehicle vehicles[MAX_VEHICLES];
    int planet_count;
    int vehicle_count;
} Galaxy;

void initialize_galaxy(Galaxy* galaxy) {
    galaxy->planet_count = 0;
    galaxy->vehicle_count = 0;
}

void add_planet(Galaxy* galaxy, const char* name, float distance, boolean life) {
    if (galaxy->planet_count < MAX_PLANETS) {
        strcpy(galaxy->planets[galaxy->planet_count].name, name);
        galaxy->planets[galaxy->planet_count].distance_from_earth = distance;
        galaxy->planets[galaxy->planet_count].has_life = life;
        galaxy->planet_count++;
    } else {
        printf("Maximum planets reached.\n");
    }
}

void add_vehicle(Galaxy* galaxy, const char* type, float speed, float fuel) {
    if (galaxy->vehicle_count < MAX_VEHICLES) {
        strcpy(galaxy->vehicles[galaxy->vehicle_count].type, type);
        galaxy->vehicles[galaxy->vehicle_count].speed = speed;
        galaxy->vehicles[galaxy->vehicle_count].fuel = fuel;
        galaxy->vehicle_count++;
    } else {
        printf("Maximum vehicles reached.\n");
    }
}

void list_planets(const Galaxy* galaxy) {
    printf("Available Planets:\n");
    for (int i = 0; i < galaxy->planet_count; i++) {
        printf("%d: %s (%.2f light-years, %s)\n", i + 1, galaxy->planets[i].name,
               galaxy->planets[i].distance_from_earth,
               galaxy->planets[i].has_life ? "Has life" : "No life");
    }
}

void list_vehicles(const Galaxy* galaxy) {
    printf("Available Vehicles:\n");
    for (int i = 0; i < galaxy->vehicle_count; i++) {
        printf("%d: %s (Speed: %.2f km/h, Fuel: %.2f liters)\n", i + 1,
               galaxy->vehicles[i].type,
               galaxy->vehicles[i].speed,
               galaxy->vehicles[i].fuel);
    }
}

void travel_to_planet(const Galaxy* galaxy, int vehicle_index, int planet_index) {
    if (vehicle_index < 0 || vehicle_index >= galaxy->vehicle_count ||
        planet_index < 0 || planet_index >= galaxy->planet_count) {
        printf("Invalid vehicle or planet selection.\n");
        return;
    }

    Vehicle vehicle = galaxy->vehicles[vehicle_index];
    Planet planet = galaxy->planets[planet_index];
    
    float travel_time = planet.distance_from_earth * 9.461e12 / (vehicle.speed * 1000); // in seconds
    float fuel_needed = travel_time * vehicle.speed / 100; // assuming 100 km per liter fuel consumption

    if (vehicle.fuel < fuel_needed) {
        printf("Not enough fuel to travel to %s!\n", planet.name);
        return;
    }

    vehicle.fuel -= fuel_needed;
    printf("Traveling to %s...\n", planet.name);
    sleep(1);
    printf("Arrived at %s!\n", planet.name);
}

int main() {
    Galaxy galaxy;
    initialize_galaxy(&galaxy);
    
    add_planet(&galaxy, "Planet X", 4.2, TRUE);
    add_planet(&galaxy, "Planet Y", 6.5, FALSE);
    add_planet(&galaxy, "Planet Z", 7.0, TRUE);
    add_planet(&galaxy, "Planet Alpha", 3.1, FALSE);
    add_planet(&galaxy, "Planet Beta", 5.5, TRUE);
    
    add_vehicle(&galaxy, "Starship", 50000, 2000);
    add_vehicle(&galaxy, "Cargo Ship", 30000, 3000);
    add_vehicle(&galaxy, "Explorer", 70000, 1500);
    
    list_planets(&galaxy);
    list_vehicles(&galaxy);
    
    int vehicle_index, planet_index;
    printf("Select a vehicle (1-%d): ", galaxy.vehicle_count);
    scanf("%d", &vehicle_index);
    vehicle_index--; // Adjust for zero-index

    printf("Select a planet (1-%d): ", galaxy.planet_count);
    scanf("%d", &planet_index);
    planet_index--; // Adjust for zero-index

    travel_to_planet(&galaxy, vehicle_index, planet_index);

    return 0;
}