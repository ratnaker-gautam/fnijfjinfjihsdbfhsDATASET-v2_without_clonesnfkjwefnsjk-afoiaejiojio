//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_ALIENS 3
#define MAX_ITEMS 10

typedef struct {
    char name[30];
    int health;
    int attack;
} Alien;

typedef struct {
    char name[30];
    char description[100];
} Item;

typedef struct {
    char name[30];
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
    Alien aliens[MAX_ALIENS];
    int alien_count;
} Planet;

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Zorgon");
    strcpy(planets[0].description, "A fiery planet filled with lava rivers.");
    planets[0].item_count = 0;
    planets[0].alien_count = 2;
    strcpy(planets[0].aliens[0].name, "Flame Beast");
    planets[0].aliens[0].health = 50;
    planets[0].aliens[0].attack = 15;
    strcpy(planets[0].aliens[1].name, "Lava Ghoul");
    planets[0].aliens[1].health = 40;
    planets[0].aliens[1].attack = 10;

    // Initialize additional planets (abbreviated for brevity)
    // Fill with more sample data as shown in Zorgon
}

void display_planets(Planet planets[], int count) {
    printf("Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - %s\n", i + 1, planets[i].name, planets[i].description);
    }
}

void display_alien(Alien alien) {
    printf("%s | Health: %d | Attack: %d\n", alien.name, alien.health, alien.attack);
}

void explore_planet(Planet *planet) {
    printf("You are exploring %s.\n", planet->name);
    if (planet->alien_count > 0) {
        printf("You encounter aliens!\n");
        for (int i = 0; i < planet->alien_count; i++) {
            display_alien(planet->aliens[i]);
        }
    } else {
        printf("The planet is peaceful, no aliens in sight.\n");
    }
}

void pickup_item(Planet *planet) {
    if (planet->item_count > 0) {
        printf("Items available to pick up:\n");
        for (int i = 0; i < planet->item_count; i++) {
            printf("%d. %s - %s\n", i + 1, planet->items[i].name, planet->items[i].description);
        }
        // Simulating item pickup
        printf("You pick up %s.\n", planet->items[0].name);
    } else {
        printf("No items available on this planet.\n");
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    int planet_count = 0;
    
    initialize_planets(planets);
    planet_count = 1;  // Assume we initialized one planet for brevity

    int choice;
    while (1) {
        printf("\nWelcome to the Space Adventure!\n");
        display_planets(planets, planet_count);
        printf("\nSelect a planet to explore (1-%d) or 0 to exit: ", planet_count);
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("Exiting the adventure. Safe travels!\n");
            break;
        } else if (choice < 1 || choice > planet_count) {
            printf("Invalid choice! Please try again.\n");
            continue;
        }
        
        explore_planet(&planets[choice - 1]);
        pickup_item(&planets[choice - 1]);

        // Additional game logic can be added here (battles, further exploration)
    }

    return 0;
}