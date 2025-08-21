//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SHIPS 10
#define MAX_PLANETS 5
#define MAX_RESOURCES 3

typedef struct {
    char name[20];
    int resources[MAX_RESOURCES];
} Planet;

typedef struct {
    char name[20];
    int fuel;
    int cargo[MAX_RESOURCES];
} Ship;

Planet planets[MAX_PLANETS];
Ship ships[MAX_SHIPS];
int planet_count = 0;
int ship_count = 0;

// Function declarations
void init_planets();
void init_ships();
void display_planets();
void display_ships();
void travel_to_planet(int ship_index, int planet_index);
void collect_resources(int ship_index, int planet_index);
void show_resources(int ship_index);

int main() {
    srand(time(NULL));
    init_planets();
    init_ships();

    int choice;
    while(1) {
        printf("\n--- Space Adventure ---\n");
        printf("1. Show Planets\n");
        printf("2. Show Ships\n");
        printf("3. Travel to Planet\n");
        printf("4. Collect Resources\n");
        printf("5. Show Ship Resources\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                display_planets();
                break;
            case 2:
                display_ships();
                break;
            case 3: {
                int ship_index, planet_index;
                printf("Select Ship (0 to %d): ", ship_count - 1);
                scanf("%d", &ship_index);
                printf("Select Planet (0 to %d): ", planet_count - 1);
                scanf("%d", &planet_index);
                travel_to_planet(ship_index, planet_index);
                break;
            }
            case 4: {
                int ship_index, planet_index;
                printf("Select Ship (0 to %d): ", ship_count - 1);
                scanf("%d", &ship_index);
                printf("Select Planet (0 to %d): ", planet_count - 1);
                scanf("%d", &planet_index);
                collect_resources(ship_index, planet_index);
                break;
            }
            case 5: {
                int ship_index;
                printf("Select Ship (0 to %d): ", ship_count - 1);
                scanf("%d", &ship_index);
                show_resources(ship_index);
                break;
            }
            case 6:
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

void init_planets() {
    const char* planet_names[] = {"Mars", "Venus", "Jupiter", "Saturn", "Neptune"};
    planet_count = sizeof(planet_names) / sizeof(planet_names[0]);

    for(int i = 0; i < planet_count; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", planet_names[i]);
        for (int j = 0; j < MAX_RESOURCES; j++) {
            planets[i].resources[j] = rand() % 100; // Random resources between 0-99
        }
    }
}

void init_ships() {
    const char* ship_names[] = {"Explorer", "Voyager", "Endeavour", "Discovery", "Pioneer"};
    ship_count = sizeof(ship_names) / sizeof(ship_names[0]);

    for(int i = 0; i < ship_count; i++) {
        snprintf(ships[i].name, sizeof(ships[i].name), "%s", ship_names[i]);
        ships[i].fuel = 100; // Starting fuel
        for (int j = 0; j < MAX_RESOURCES; j++) {
            ships[i].cargo[j] = 0; // Starting cargo
        }
    }
}

void display_planets() {
    printf("\nAvailable Planets:\n");
    for(int i = 0; i < planet_count; i++) {
        printf("%d. %s - Resources: ", i, planets[i].name);
        for(int j = 0; j < MAX_RESOURCES; j++) {
            printf("%d ", planets[i].resources[j]);
        }
        printf("\n");
    }
}

void display_ships() {
    printf("\nAvailable Ships:\n");
    for(int i = 0; i < ship_count; i++) {
        printf("%d. %s - Fuel: %d\n", i, ships[i].name, ships[i].fuel);
    }
}

void travel_to_planet(int ship_index, int planet_index) {
    if(ships[ship_index].fuel > 0) {
        ships[ship_index].fuel -= 10; // Cost of traveling
        printf("Traveling to %s...\n", planets[planet_index].name);
    } else {
        printf("Not enough fuel to travel!\n");
    }
}

void collect_resources(int ship_index, int planet_index) {
    for (int j = 0; j < MAX_RESOURCES; j++) {
        if (planets[planet_index].resources[j] > 0) {
            ships[ship_index].cargo[j] += 10; // Collect 10 units
            planets[planet_index].resources[j] -= 10;
            printf("Collected 10 units of resource %d from %s\n", j, planets[planet_index].name);
        }
    }
}

void show_resources(int ship_index) {
    printf("Resources on %s:\n", ships[ship_index].name);
    for (int j = 0; j < MAX_RESOURCES; j++) {
        printf("Resource %d: %d units\n", j, ships[ship_index].cargo[j]);
    }
}