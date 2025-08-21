//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SHIPS 5
#define MAX_PLANETS 10
#define MAX_RESOURCES 100
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resources;
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel;
    int cargo_space;
    int stored_resources;
} Spaceship;

Planet planets[MAX_PLANETS];
Spaceship ships[MAX_SHIPS];
int num_planets = 0;
int num_ships = 0;

void initialize_planets() {
    srand(time(0));
    const char* planet_names[] = {"Zeltron", "Morpheus", "Xenon", "Nerak", "Qretor", "Wynn", "Cyris", "Lunara", "Parthenon", "Galactica"};
    for(int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, planet_names[i]);
        planets[i].resources = rand() % MAX_RESOURCES + 1;
    }
    num_planets = MAX_PLANETS;
}

void initialize_ships() {
    const char* ship_names[] = {"SS Enterprise", "USS Voyager", "SS Defiant", "SS Discovery", "SS Galactica"};
    for(int i = 0; i < MAX_SHIPS; i++) {
        strcpy(ships[i].name, ship_names[i]);
        ships[i].fuel = rand() % 100 + 50;
        ships[i].cargo_space = rand() % 50 + 1;
        ships[i].stored_resources = 0;
    }
    num_ships = MAX_SHIPS;
}

void display_planets() {
    printf("\nAvailable Planets:\n");
    for(int i = 0; i < num_planets; i++) {
        printf("%d. %s - Resources: %d\n", i + 1, planets[i].name, planets[i].resources);
    }
}

void display_ships() {
    printf("\nAvailable Spaceships:\n");
    for(int i = 0; i < num_ships; i++) {
        printf("%d. %s - Fuel: %d | Cargo Space: %d | Stored Resources: %d\n", 
                i + 1, ships[i].name, ships[i].fuel, ships[i].cargo_space, ships[i].stored_resources);
    }
}

void travel_to_planet(int ship_index, int planet_index) {
    if (ship_index >= 0 && ship_index < num_ships && planet_index >= 0 && planet_index < num_planets) {
        if (ships[ship_index].fuel < 15) {
            printf("Not enough fuel to travel to %s!\n", planets[planet_index].name);
        } else {
            ships[ship_index].fuel -= 15;
            printf("Travelling to %s...\n", planets[planet_index].name);
            printf("You have found %d resources there!\n", planets[planet_index].resources);
            int loadable_resources = ships[ship_index].cargo_space - ships[ship_index].stored_resources;
            if (loadable_resources > 0) {
                if (planets[planet_index].resources <= loadable_resources) {
                    ships[ship_index].stored_resources += planets[planet_index].resources;
                    printf("You loaded all resources from %s!\n", planets[planet_index].name);
                    planets[planet_index].resources = 0;
                } else {
                    ships[ship_index].stored_resources += loadable_resources;
                    planets[planet_index].resources -= loadable_resources;
                    printf("You loaded %d resources from %s!\n", loadable_resources, planets[planet_index].name);
                }
            } else {
                printf("No more cargo space available!\n");
            }
        }
    } else {
        printf("Invalid ship or planet index.\n");
    }
}

void gather_resources() {
    int ship_index, planet_index;

    display_ships();
    printf("Select a Ship (1-%d): ", num_ships);
    scanf("%d", &ship_index);
    ship_index--; // Adjust to 0-indexing

    display_planets();
    printf("Select a Planet (1-%d): ", num_planets);
    scanf("%d", &planet_index);
    planet_index--; // Adjust to 0-indexing

    travel_to_planet(ship_index, planet_index);
}

void show_status() {
    printf("\nStatus Report:\n");
    display_ships();
    display_planets();
}

int main() {
    printf("Welcome to Space Adventure!\n\n");
    initialize_planets();
    initialize_ships();

    int choice;

    do {
        printf("\nMenu:\n");
        printf("1. Gather Resources\n");
        printf("2. Show Status\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                gather_resources();
                break;
            case 2:
                show_status();
                break;
            case 3:
                printf("Exiting the Space Adventure...\n");
                break;
            default:
                printf("Invalid choice, try again.\n");
        }
    } while (choice != 3);

    return 0;
}