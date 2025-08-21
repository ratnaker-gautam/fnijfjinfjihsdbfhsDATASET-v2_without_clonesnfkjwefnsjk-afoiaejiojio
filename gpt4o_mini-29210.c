//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_RESOURCES 10
#define MAX_SHIPS 3

typedef struct {
    char name[20];
    int resources[MAX_RESOURCES];
} Planet;

typedef struct {
    char name[20];
    int cargo[MAX_RESOURCES];
} Spaceship;

typedef struct {
    Planet planets[MAX_PLANETS];
    int planet_count;
} Galaxy;

void initialize_galaxy(Galaxy* galaxy) {
    galaxy->planet_count = MAX_PLANETS;
    const char *planet_names[] = {"Zeta", "Xion", "Beta", "Tau", "Gamma"};
    
    for (int i = 0; i < galaxy->planet_count; i++) {
        strcpy(galaxy->planets[i].name, planet_names[i]);
        for (int j = 0; j < MAX_RESOURCES; j++) {
            galaxy->planets[i].resources[j] = rand() % 100; // Random resources (0-99)
        }
    }
}

void print_planets(Galaxy* galaxy) {
    printf("Planets in the Galaxy:\n");
    for (int i = 0; i < galaxy->planet_count; i++) {
        printf("Planet: %s\n", galaxy->planets[i].name);
        printf("Resources: ");
        for (int j = 0; j < MAX_RESOURCES; j++) {
            printf("%d ", galaxy->planets[i].resources[j]);
        }
        printf("\n");
    }
}

void initialize_spaceships(Spaceship* ships) {
    const char *ship_names[] = {"SS Discovery", "SS Voyager", "SS Explorer"};
    
    for (int i = 0; i < MAX_SHIPS; i++) {
        strcpy(ships[i].name, ship_names[i]);
        for (int j = 0; j < MAX_RESOURCES; j++) {
            ships[i].cargo[j] = 0; // Initialize cargo to 0
        }
    }
}

void print_ships(Spaceship* ships) {
    printf("\nSpaceships in the fleet:\n");
    for (int i = 0; i < MAX_SHIPS; i++) {
        printf("Spaceship: %s\n", ships[i].name);
        printf("Cargo: ");
        for (int j = 0; j < MAX_RESOURCES; j++) {
            printf("%d ", ships[i].cargo[j]);
        }
        printf("\n");
    }
}

void gather_resources(Galaxy* galaxy, Spaceship* ship, int planet_index) {
    for (int j = 0; j < MAX_RESOURCES; j++) {
        ship->cargo[j] += galaxy->planets[planet_index].resources[j];
        galaxy->planets[planet_index].resources[j] = 0; // Planet resources depleted after gathering
    }
    printf("%s gathered resources from %s.\n", ship->name, galaxy->planets[planet_index].name);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Galaxy galaxy;
    initialize_galaxy(&galaxy);
    print_planets(&galaxy);

    Spaceship ships[MAX_SHIPS];
    initialize_spaceships(ships);
    print_ships(ships);

    int action = 0;
    while (action != 4) {
        printf("\nSelect an action: \n1. Gather resources\n2. View ships\n3. View planets\n4. Exit\n");
        scanf("%d", &action);

        if (action == 1) {
            int ship_index, planet_index;
            printf("Select spaceship (0 - %d): ", MAX_SHIPS - 1);
            scanf("%d", &ship_index);
            printf("Select planet (0 - %d): ", MAX_PLANETS - 1);
            scanf("%d", &planet_index);

            if (ship_index < 0 || ship_index >= MAX_SHIPS || planet_index < 0 || planet_index >= MAX_PLANETS) {
                printf("Invalid selection!\n");
            } else {
                gather_resources(&galaxy, &ships[ship_index], planet_index);
            }
        } else if (action == 2) {
            print_ships(ships);
        } else if (action == 3) {
            print_planets(&galaxy);
        } else if (action == 4) {
            printf("Exiting the game. Safe travels!\n");
        } else {
            printf("Invalid action. Try again!\n");
        }
    }

    return 0;
}