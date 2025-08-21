//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ADVENTURES 5
#define MAX_SHIPS 3
#define BUFFER_SIZE 256

typedef struct {
    char name[20];
    int fuel;
    int health;
} Spaceship;

typedef struct {
    char description[BUFFER_SIZE];
    int resource_found;
} Adventure;

void initialize_spaceships(Spaceship ships[]) {
    strcpy(ships[0].name, "Star Voyager");
    ships[0].fuel = 100;
    ships[0].health = 100;

    strcpy(ships[1].name, "Cosmic Explorer");
    ships[1].fuel = 90;
    ships[1].health = 85;

    strcpy(ships[2].name, "Galactic Cruiser");
    ships[2].fuel = 80;
    ships[2].health = 90;
}

void initialize_adventures(Adventure adventures[]) {
    strcpy(adventures[0].description, "You drift through a serene nebula filled with vibrant colors.");
    adventures[0].resource_found = 20;

    strcpy(adventures[1].description, "You encounter a field of asteroids, glittering with hidden minerals.");
    adventures[1].resource_found = 50;

    strcpy(adventures[2].description, "A tranquil planet with lush forests and gentle streams appears on your radar.");
    adventures[2].resource_found = 30;

    strcpy(adventures[3].description, "A peaceful space station orbits a nearby planet, offering help.");
    adventures[3].resource_found = 10;

    strcpy(adventures[4].description, "You discover a comet with ice and precious crystals.");
    adventures[4].resource_found = 40;
}

void embark_on_adventure(Spaceship *ship, Adventure adventure) {
    if (ship->fuel <= 0) {
        printf("You've run out of fuel! Please refuel before heading out.\n");
        return;
    }

    printf("\n--- Adventure Begins for %s ---\n", ship->name);
    printf("%s\n", adventure.description);
    printf("You found %d resources!\n", adventure.resource_found);

    ship->fuel -= 10; // Decrease fuel with each adventure
    printf("%s's fuel is now %d.\n", ship->name, ship->fuel);
}

void display_spaceships(Spaceship ships[], int count) {
    printf("\nAvailable Spaceships:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - Fuel: %d, Health: %d\n", i + 1, ships[i].name, ships[i].fuel, ships[i].health);
    }
}

int select_spaceship(Spaceship ships[], int count) {
    int choice;
    printf("\nSelect a spaceship (1-%d): ", count);
    scanf("%d", &choice);
    
    while (choice < 1 || choice > count) {
        printf("Invalid selection. Choose again (1-%d): ", count);
        scanf("%d", &choice);
    }
    
    return choice - 1;
}

int main() {
    Spaceship ships[MAX_SHIPS];
    Adventure adventures[MAX_ADVENTURES];

    // Initialize spaceships and adventures
    initialize_spaceships(ships);
    initialize_adventures(adventures);
    
    printf("Welcome to the Peaceful Space Adventure!\n");
    printf("In this tranquil universe, explore, and gather resources while maintaining harmony with the cosmos.\n");

    int spaceship_choice = select_spaceship(ships, MAX_SHIPS);
    Spaceship *selected_ship = &ships[spaceship_choice];

    // Start 3 adventures
    for (int i = 0; i < 3; i++) {
        printf("\n--- Adventure %d ---\n", i + 1);
        embark_on_adventure(selected_ship, adventures[i]);
    }

    printf("\nThank you for participating in this peaceful space journey!\n");
    printf("Fuel level: %d, Health: %d\n", selected_ship->fuel, selected_ship->health);
    printf("Safe travels in the vast cosmos!\n");

    return 0;
}