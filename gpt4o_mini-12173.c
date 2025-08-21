//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3
#define MAX_GOODS 10

typedef struct {
    char name[30];
    int resources;
    int max_population;
    int current_population;
    char goods[MAX_GOODS][30];
} Planet;

typedef struct {
    char name[30];
    int fuel;
    int cargo_capacity;
    char cargo[MAX_GOODS][30];
    int cargo_count;
} Spaceship;

Planet planets[MAX_PLANETS];
Spaceship ships[MAX_SHIPS];
int planet_count = 0;
int ship_count = 0;

void initialize_planets() {
    strcpy(planets[0].name, "Titan");
    planets[0].resources = 100;
    planets[0].max_population = 5000;
    planets[0].current_population = 2000;
    strcpy(planets[0].goods[0], "Water");
    strcpy(planets[0].goods[1], "Minerals");

    strcpy(planets[1].name, "Mars");
    planets[1].resources = 80;
    planets[1].max_population = 8000;
    planets[1].current_population = 5000;
    strcpy(planets[1].goods[0], "Iron");
    strcpy(planets[1].goods[1], "Hydrogen");

    strcpy(planets[2].name, "Venus");
    planets[2].resources = 60;
    planets[2].max_population = 6000;
    planets[2].current_population = 3500;
    strcpy(planets[2].goods[0], "Sulfur");
    strcpy(planets[2].goods[1], "Carbon Dioxide");

    planet_count = 3;
}

void initialize_ships() {
    strcpy(ships[0].name, "SS Discovery");
    ships[0].fuel = 100;
    ships[0].cargo_capacity = 5;
    ships[0].cargo_count = 0;

    strcpy(ships[1].name, "SS Voyager");
    ships[1].fuel = 80;
    ships[1].cargo_capacity = 6;
    ships[1].cargo_count = 0;

    ship_count = 2;
}

void travel(int ship_index, int planet_index) {
    if (ships[ship_index].fuel <= 0) {
        printf("%s does not have enough fuel to travel!\n", ships[ship_index].name);
        return;
    }

    printf("%s is traveling to %s...\n", ships[ship_index].name, planets[planet_index].name);
    ships[ship_index].fuel -= 10; // Decrease fuel by 10 per travel
    printf("Arrived at %s! Remaining fuel: %d\n", planets[planet_index].name, ships[ship_index].fuel);
}

void collect_resources(int ship_index, int planet_index) {
    if (ships[ship_index].cargo_count >= ships[ship_index].cargo_capacity) {
        printf("%s's cargo hold is full!\n", ships[ship_index].name);
        return;
    }

    if (planets[planet_index].resources <= 0) {
        printf("%s has no resources left to collect!\n", planets[planet_index].name);
        return;
    }

    printf("%s is collecting resources from %s...\n", ships[ship_index].name, planets[planet_index].name);
    strcpy(ships[ship_index].cargo[ships[ship_index].cargo_count], planets[planet_index].goods[0]);
    ships[ship_index].cargo_count++;
    planets[planet_index].resources--;
    
    printf("Collected %s! Total cargo: %d\n", ships[ship_index].cargo[ships[ship_index].cargo_count - 1], ships[ship_index].cargo_count);
}

void print_status() {
    printf("\nCurrent Status:\n");
    for (int i = 0; i < ship_count; i++) {
        printf("Spaceship: %s, Fuel: %d, Cargo Count: %d\n", ships[i].name, ships[i].fuel, ships[i].cargo_count);
        for (int j = 0; j < ships[i].cargo_count; j++) {
            printf("  Cargo[%d]: %s\n", j, ships[i].cargo[j]);
        }
    }

    for (int i = 0; i < planet_count; i++) {
        printf("Planet: %s, Resources: %d, Population: %d/%d\n", planets[i].name, planets[i].resources, planets[i].current_population, planets[i].max_population);
    }
}

int main() {
    srand(time(NULL));
    initialize_planets();
    initialize_ships();

    int ship_index = 0;
    int planet_index = 0;
    
    travel(ship_index, planet_index);
    collect_resources(ship_index, planet_index);
    print_status();
    
    int next_planet = 1;
    travel(ship_index, next_planet);
    collect_resources(ship_index, next_planet);
    print_status();

    return 0;
}