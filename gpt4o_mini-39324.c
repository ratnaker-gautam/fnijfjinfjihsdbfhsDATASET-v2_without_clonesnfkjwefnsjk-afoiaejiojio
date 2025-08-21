//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_NAME_LENGTH 20
#define MAX_ACTION_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resources;
    int danger_level;
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel;
    int health;
} Spaceship;

void initialize_planets(Planet planets[], int count) {
    const char *planet_names[] = {
        "Zyphon", "Kriton", "Oberon", "Weyron", "Axon"
    };

    for (int i = 0; i < count; i++) {
        strncpy(planets[i].name, planet_names[i], MAX_NAME_LENGTH);
        planets[i].resources = rand() % 100 + 1; // Resources between 1 and 100
        planets[i].danger_level = rand() % 10;    // Danger level between 0 and 9
    }
}

void print_planets(const Planet planets[], int count) {
    printf("Available Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - Resources: %d, Danger Level: %d\n", 
            i + 1, planets[i].name, planets[i].resources, planets[i].danger_level);
    }
}

void explore_planet(Spaceship *ship, Planet *planet) {
    if (ship->fuel < 10) {
        printf("Not enough fuel to explore the planet %s!\n", planet->name);
        return;
    }

    ship->fuel -= 10; // Consuming fuel for exploration
    printf("Exploring planet %s...\n", planet->name);
    
    if (planet->danger_level > 5) {
        printf("It's dangerous out here! You encountered hostile aliens!\n");
        ship->health -= 20; // Losing health in dangerous situation
        if (ship->health <= 0) {
            printf("Your ship has been destroyed. Game Over!\n");
            exit(0);
        }
    } else {
        printf("Success! You collected %d resources from %s!\n", planet->resources, planet->name);
    }

    // Resetting the planet resources since they have been explored
    planet->resources = 0; 
}

void fuel_up(Spaceship *ship) {
    printf("Recharging fuel...\n");
    ship->fuel += 50; // Refuel action
    if (ship->fuel > 100) ship->fuel = 100;
    printf("Fuel recharged to %d.\n", ship->fuel);
}

void repair_ship(Spaceship *ship) {
    printf("Repairing the spaceship...\n");
    ship->health += 20; // Repair action
    if (ship->health > 100) ship->health = 100;
    printf("Ship health restored to %d.\n", ship->health);
}

void display_status(const Spaceship *ship) {
    printf("Spaceship Status:\n");
    printf("Name: %s, Fuel: %d, Health: %d\n", ship->name, ship->fuel, ship->health);
}

int main() {
    srand(time(NULL)); // Initialize random seed

    // Initialize spaceship
    Spaceship ship = {"Star Voyager", 100, 100};

    // Initialize planets
    Planet planets[MAX_PLANETS];
    initialize_planets(planets, MAX_PLANETS);

    int choice;
    
    printf("Welcome to the Space Adventure!\n");

    while (1) {
        printf("\nChoose your action:\n");
        printf("1. Display Status\n");
        printf("2. Display Planets\n");
        printf("3. Explore a Planet\n");
        printf("4. Refuel\n");
        printf("5. Repair Ship\n");
        printf("6. Exit Game\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_status(&ship);
                break;
            case 2:
                print_planets(planets, MAX_PLANETS);
                break;
            case 3:
                printf("Which planet would you like to explore? (1-%d): ", MAX_PLANETS);
                int planet_choice;
                scanf("%d", &planet_choice);
                if (planet_choice < 1 || planet_choice > MAX_PLANETS) {
                    printf("Invalid planet choice!\n");
                } else {
                    explore_planet(&ship, &planets[planet_choice - 1]);
                }
                break;
            case 4:
                fuel_up(&ship);
                break;
            case 5:
                repair_ship(&ship);
                break;
            case 6:
                printf("Exiting game. Safe travels!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}