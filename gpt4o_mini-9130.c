//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SPACESHIPS 10
#define MAX_PLANETS 5
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int fuel;
    int shields;
    int weapon_power;
} Spaceship;

typedef struct {
    char name[NAME_LENGTH];
    int resources;
} Planet;

void create_spaceships(Spaceship spaceships[], int count) {
    for (int i = 0; i < count; i++) {
        sprintf(spaceships[i].name, "Spaceship_%d", i + 1);
        spaceships[i].fuel = rand() % 100 + 1;
        spaceships[i].shields = rand() % 100 + 1;
        spaceships[i].weapon_power = rand() % 50 + 1;
    }
}

void create_planets(Planet planets[], int count) {
    for (int i = 0; i < count; i++) {
        sprintf(planets[i].name, "Planet_%d", i + 1);
        planets[i].resources = rand() % 100 + 1;
    }
}

void display_spaceships(const Spaceship spaceships[], int count) {
    printf("\nAvailable Spaceships:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - Fuel: %d, Shields: %d, Weapon Power: %d\n", 
               spaceships[i].name, spaceships[i].fuel, 
               spaceships[i].shields, spaceships[i].weapon_power);
    }
}

void display_planets(const Planet planets[], int count) {
    printf("\nPlanets to Explore:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - Resources: %d\n", planets[i].name, planets[i].resources);
    }
}

void explore_planet(Spaceship *spaceship, Planet *planet) {
    if (spaceship->fuel >= 20) {
        spaceship->fuel -= 20;
        printf("\nExploring %s... Found %d resources!\n", planet->name, planet->resources);
        spaceship->fuel += planet->resources;  // Gain resources as fuel
        planet->resources = 0;  // Resources are depleted
    } else {
        printf("\nNot enough fuel to explore %s.\n", planet->name);
    }
}

void repair_shields(Spaceship *spaceship) {
    int cost = 30;
    if (spaceship->fuel >= cost) {
        spaceship->fuel -= cost;
        spaceship->shields = 100; // Max shield repair
        printf("\n%s repaired shields to 100.\n", spaceship->name);
    } else {
        printf("\nNot enough fuel to repair shields.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Spaceship spaceships[MAX_SPACESHIPS];
    Planet planets[MAX_PLANETS];
    int spaceship_count = 3;
    int planet_count = 5;
    
    // Create spaceships and planets
    create_spaceships(spaceships, spaceship_count);
    create_planets(planets, planet_count);

    int menu_choice, spaceship_choice;
    do {
        printf("\n--- Space Adventure ---\n");
        printf("1. Display Spaceships\n");
        printf("2. Display Planets\n");
        printf("3. Explore a Planet\n");
        printf("4. Repair Shields\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &menu_choice);

        switch(menu_choice) {
            case 1:
                display_spaceships(spaceships, spaceship_count);
                break;
            case 2:
                display_planets(planets, planet_count);
                break;
            case 3:
                printf("Choose a spaceship (1-%d): ", spaceship_count);
                scanf("%d", &spaceship_choice);
                if (spaceship_choice > 0 && spaceship_choice <= spaceship_count) {
                    int planet_choice;
                    printf("Choose a planet to explore (1-%d): ", planet_count);
                    scanf("%d", &planet_choice);
                    if (planet_choice > 0 && planet_choice <= planet_count) {
                        explore_planet(&spaceships[spaceship_choice - 1], &planets[planet_choice - 1]);
                    } else {
                        printf("Invalid planet choice.\n");
                    }
                } else {
                    printf("Invalid spaceship choice.\n");
                }
                break;
            case 4:
                printf("Choose a spaceship to repair (1-%d): ", spaceship_count);
                scanf("%d", &spaceship_choice);
                if (spaceship_choice > 0 && spaceship_choice <= spaceship_count) {
                    repair_shields(&spaceships[spaceship_choice - 1]);
                } else {
                    printf("Invalid spaceship choice.\n");
                }
                break;
            case 5:
                printf("Exiting the Space Adventure. Safe travels!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while(menu_choice != 5);
    
    return 0;
}