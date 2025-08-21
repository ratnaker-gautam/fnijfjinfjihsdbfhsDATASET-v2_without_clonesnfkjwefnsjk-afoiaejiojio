//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3
#define NAME_LENGTH 20
#define MAX_GALAXY_SIZE 100

typedef struct {
    char name[NAME_LENGTH];
    int distance;
    int resources;
} Planet;

typedef struct {
    char name[NAME_LENGTH];
    int fuel;
    int cargo;
} Ship;

typedef struct {
    Planet planets[MAX_PLANETS];
    int planet_count;
    Ship ships[MAX_SHIPS];
    int ship_count;
} Galaxy;

void create_planets(Galaxy *galaxy) {
    const char *names[] = {"Zorgon", "Aqua", "Terra", "Voltra", "Cryos"};
    for(int i = 0; i < MAX_PLANETS; i++) {
        strcpy(galaxy->planets[i].name, names[i]);
        galaxy->planets[i].distance = rand() % 200 + 50;
        galaxy->planets[i].resources = rand() % 500 + 100;
    }
    galaxy->planet_count = MAX_PLANETS;
}

void create_ships(Galaxy *galaxy) {
    const char *names[] = {"Falcon", "Invincible", "Discovery"};
    for (int i = 0; i < MAX_SHIPS; i++) {
        strcpy(galaxy->ships[i].name, names[i]);
        galaxy->ships[i].fuel = rand() % 300 + 200;
        galaxy->ships[i].cargo = 0;
    }
    galaxy->ship_count = MAX_SHIPS;
}

void display_planets(Galaxy *galaxy) {
    printf("\nPlanets in the Galaxy:\n");
    for(int i = 0; i < galaxy->planet_count; i++) {
        printf("Planet %s: Distance = %d, Resources = %d\n", 
               galaxy->planets[i].name, 
               galaxy->planets[i].distance, 
               galaxy->planets[i].resources);
    }
}

void display_ships(Galaxy *galaxy) {
    printf("\nAvailable Ships:\n");
    for(int i = 0; i < galaxy->ship_count; i++) {
        printf("Ship %s: Fuel = %d, Cargo = %d\n", 
               galaxy->ships[i].name, 
               galaxy->ships[i].fuel, 
               galaxy->ships[i].cargo);
    }
}

void travel(Galaxy *galaxy, int ship_index, int planet_index) {
    if (ship_index >= MAX_SHIPS || planet_index >= MAX_PLANETS) {
        printf("Invalid ship or planet index!\n");
        return;
    }
    Ship *ship = &galaxy->ships[ship_index];
    Planet *planet = &galaxy->planets[planet_index];

    if (ship->fuel < planet->distance) {
        printf("Not enough fuel to travel to %s!\n", planet->name);
        return;
    }

    ship->fuel -= planet->distance;
    ship->cargo += planet->resources;
    planet->resources = 0; // resources have been collected

    printf("Traveling to %s...\n", planet->name);
    printf("Collected resources: %d\n", ship->cargo);
    printf("Remaining fuel: %d\n", ship->fuel);
}

int main() {
    srand(time(NULL));
    Galaxy galaxy;
    create_planets(&galaxy);
    create_ships(&galaxy);
    
    int choice;
    do {
        printf("\nWelcome to the Galaxy Explorer!\n");
        printf("1. View Planets\n");
        printf("2. View Ships\n");
        printf("3. Travel to a Planet\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                display_planets(&galaxy);
                break;
            case 2:
                display_ships(&galaxy);
                break;
            case 3: {
                int ship_index, planet_index;
                printf("Enter ship index (0-%d): ", galaxy.ship_count - 1);
                scanf("%d", &ship_index);
                printf("Enter planet index (0-%d): ", galaxy.planet_count - 1);
                scanf("%d", &planet_index);
                travel(&galaxy, ship_index, planet_index);
                break;
            }
            case 4:
                printf("Exiting the Galaxy Explorer. Safe travels!\n");
                break;
            default:
                printf("Invalid choice. Please select again.\n");
        }
    } while(choice != 4);
    
    return 0;
}