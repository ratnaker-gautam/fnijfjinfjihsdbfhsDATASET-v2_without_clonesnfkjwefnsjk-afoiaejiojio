//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SHIPS 5
#define MAX_PLANETS 5
#define DISTANCE_THRESHOLD 100

typedef struct {
    char name[20];
    int position;
    int fuel;
} Spaceship;

typedef struct {
    char name[20];
    int position;
    int resource;
} Planet;

void initialize_spaceships(Spaceship ships[]) {
    for (int i = 0; i < MAX_SHIPS; i++) {
        sprintf(ships[i].name, "Ship_%d", i + 1);
        ships[i].position = rand() % 100;
        ships[i].fuel = rand() % 100 + 50;  // Fuel between 50 and 150
    }
}

void initialize_planets(Planet planets[]) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        sprintf(planets[i].name, "Planet_%d", i + 1);
        planets[i].position = rand() % 100;
        planets[i].resource = rand() % 100;  // Resources are between 0 and 99
    }
}

void print_spaceships(const Spaceship ships[]) {
    printf("\n--- Spaceships ---\n");
    for (int i = 0; i < MAX_SHIPS; i++) {
        printf("Name: %s, Position: %d, Fuel: %d\n", ships[i].name, ships[i].position, ships[i].fuel);
    }
}

void print_planets(const Planet planets[]) {
    printf("\n--- Planets ---\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Name: %s, Position: %d, Resources: %d\n", planets[i].name, planets[i].position, planets[i].resource);
    }
}

int calculate_distance(int ship_pos, int planet_pos) {
    return abs(ship_pos - planet_pos);
}

void explore_planets(Spaceship *ship, Planet planets[]) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        int distance = calculate_distance(ship->position, planets[i].position);
        if (distance < DISTANCE_THRESHOLD && ship->fuel > distance) {
            ship->fuel -= distance;  // Fuel consumption
            printf("%s has explored %s, collected %d resources!\n", ship->name, planets[i].name, planets[i].resource);
            planets[i].resource = 0;  // Resources are now depleted
        } else if (ship->fuel <= distance) {
            printf("%s does not have enough fuel to reach %s.\n", ship->name, planets[i].name);
        }
    }
}

void make_move(Spaceship *ship) {
    int move_distance = rand() % 20 + 1; // Move between 1 and 20 units
    ship->position += move_distance;
    printf("%s moved %d units to position %d.\n", ship->name, move_distance, ship->position);
}

int main() {
    srand(time(NULL));
    
    Spaceship ships[MAX_SHIPS];
    Planet planets[MAX_PLANETS];

    initialize_spaceships(ships);
    initialize_planets(planets);

    print_spaceships(ships);
    print_planets(planets);

    for (int turn = 1; turn <= 5; turn++) {
        printf("\n--- Turn %d ---\n", turn);
        for (int i = 0; i < MAX_SHIPS; i++) {
            make_move(&ships[i]);
            explore_planets(&ships[i], planets);
        }
        print_spaceships(ships);
        print_planets(planets);
    }

    printf("\n--- Space Adventure Complete! ---\n");

    return 0;
}