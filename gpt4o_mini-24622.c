//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_SHIPS 3
#define MAX_ENCOUNTERS 5

typedef struct {
    char name[50];
    int resources;
} Planet;

typedef struct {
    char name[50];
    int health;
    int fuel;
    int cargo;
} Spaceship;

void initializePlanets(Planet planets[MAX_PLANETS]) {
    const char *planet_names[MAX_PLANETS] = {
        "Zyphos",
        "Kronus",
        "Lumeria",
        "Vortex",
        "Xanadu"
    };
    
    srand(time(0));
    
    for (int i = 0; i < MAX_PLANETS; i++) {
        strcpy(planets[i].name, planet_names[i]);
        planets[i].resources = rand() % 100 + 1; // Random resources between 1 and 100
    }
}

void initializeSpaceships(Spaceship ships[MAX_SHIPS]) {
    const char *ship_names[MAX_SHIPS] = {
        "Starfighter",
        "Galactic Cruiser",
        "Nebula Explorer"
    };
    
    for (int i = 0; i < MAX_SHIPS; i++) {
        strcpy(ships[i].name, ship_names[i]);
        ships[i].health = 100; // Default health
        ships[i].fuel = 100; // Default fuel
        ships[i].cargo = 0; // Default cargo
    }
}

void displayStatus(Spaceship *ship) {
    printf("Ship: %s\n", ship->name);
    printf("Health: %d\n", ship->health);
    printf("Fuel: %d\n", ship->fuel);
    printf("Cargo: %d\n\n", ship->cargo);
}

void encounter(Spaceship *ship, Planet *planet) {
    printf("You have arrived at planet %s.\n", planet->name);
    printf("Resources Available: %d\n", planet->resources);
    
    if (ship->fuel <= 0) {
        printf("Not enough fuel to explore!\n");
        return;
    }
    
    char choice;
    printf("Do you want to gather resources? (y/n): ");
    scanf(" %c", &choice);
    
    if (choice == 'y' && planet->resources > 0) {
        int gathered = rand() % (planet->resources + 1);
        ship->cargo += gathered;
        planet->resources -= gathered;
        ship->fuel -= 10; // Consuming fuel for gathering
        
        printf("You gathered %d resources!\n", gathered);
    } else if (choice == 'n') {
        printf("You decided not to gather resources.\n");
    } else {
        printf("Invalid option or no resources left!\n");
    }
}

void travel(Spaceship *ship, Planet planets[MAX_PLANETS]) {
    int planet_index;
    
    printf("Select a planet to travel to (0-%d): ", MAX_PLANETS - 1);
    scanf("%d", &planet_index);
    
    if (planet_index < 0 || planet_index >= MAX_PLANETS) {
        printf("Invalid planet index!\n");
        return;
    }
    
    ship->fuel -= 20; // Consuming fuel for travel
    printf("Traveling to %s...\n", planets[planet_index].name);
    
    encounter(ship, &planets[planet_index]);
}

void displayPlanets(Planet planets[MAX_PLANETS]) {
    printf("Available Planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d) %s (Resources: %d)\n", i, planets[i].name, planets[i].resources);
    }
    printf("\n");
}

int main() {
    Planet planets[MAX_PLANETS];
    Spaceship ships[MAX_SHIPS];
    int option;
    
    initializePlanets(planets);
    initializeSpaceships(ships);
    
    printf("Welcome to the Space Adventure!\n");
    
    while (1) {
        printf("Choose your spaceship (0-%d): ", MAX_SHIPS - 1);
        for (int i = 0; i < MAX_SHIPS; i++) {
            displayStatus(&ships[i]);
        }
        
        scanf("%d", &option);
        
        if (option < 0 || option >= MAX_SHIPS) {
            printf("Invalid spaceship selection!\n");
            continue;
        }
        
        Spaceship *selected_ship = &ships[option];
        
        while (selected_ship->health > 0 && selected_ship->fuel > 0) {
            displayPlanets(planets);
            travel(selected_ship, planets);
            
            if (selected_ship->cargo > 100) {
                printf("Cargo full! Returning to space station.\n");
                break;
            }
            
            char continue_choice;
            printf("Do you want to continue exploring? (y/n): ");
            scanf(" %c", &continue_choice);
            
            if (continue_choice == 'n') {
                printf("Returning to space station. Your adventure ends here.\n");
                break;
            }
        }
        
        if (selected_ship->fuel <= 0) {
            printf("Fuel exhausted! You cannot continue.\n");
            break;
        }
        
        if (selected_ship->health <= 0) {
            printf("Your ship has been destroyed! Game Over.\n");
            break;
        }
    }
    
    printf("Thank you for playing!\n");
    return 0;
}