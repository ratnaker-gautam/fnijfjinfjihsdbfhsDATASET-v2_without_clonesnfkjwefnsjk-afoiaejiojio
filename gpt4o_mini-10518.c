//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define NAME_LENGTH 20
#define MAX_EXPLORERS 5

typedef struct {
    char name[NAME_LENGTH];
    float distance_from_earth; // in light years
    char description[100];
    int discovered; // 1 if discovered, 0 if not
} Planet;

typedef struct {
    char name[NAME_LENGTH];
    float energy_level;
    int exploration_count;
} Explorer;

// Function prototypes
void initialize_planets(Planet planets[], int *planet_count);
void explore_planet(Explorer *explorer, Planet *planet);
void display_planet_info(Planet *planet);
void display_explorer_status(Explorer *explorer);

int main() {
    Planet planets[MAX_PLANETS];
    Explorer explorers[MAX_EXPLORERS];
    int planet_count = 0;
    
    // Initialize random seed
    srand(time(NULL));
    
    // Initialize planets
    initialize_planets(planets, &planet_count);
    
    // Create explorers
    for (int i = 0; i < MAX_EXPLORERS; i++) {
        sprintf(explorers[i].name, "Explorer %d", i + 1);
        explorers[i].energy_level = 100.0;  // Start with 100% energy
        explorers[i].exploration_count = 0;
    }

    int choice, explorer_index, planet_index;

    do {
        printf("\n=== Space Exploration Adventure ===\n");
        printf("1. Explore a Planet\n");
        printf("2. Check Explorer Status\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Select an Explorer (0-%d): ", MAX_EXPLORERS - 1);
                scanf("%d", &explorer_index);
                if (explorer_index < 0 || explorer_index >= MAX_EXPLORERS) {
                    printf("Invalid Explorer Index!\n");
                    break;
                }

                printf("Select a Planet (0-%d): ", planet_count - 1);
                scanf("%d", &planet_index);
                if (planet_index < 0 || planet_index >= planet_count) {
                    printf("Invalid Planet Index!\n");
                    break;
                }

                explore_planet(&explorers[explorer_index], &planets[planet_index]);
                break;

            case 2:
                for (int i = 0; i < MAX_EXPLORERS; i++) {
                    display_explorer_status(&explorers[i]);
                }
                break;

            case 3:
                printf("Ending the adventure...\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }

    } while (choice != 3);

    return 0;
}

void initialize_planets(Planet planets[], int *planet_count) {
    strcpy(planets[*planet_count].name, "Zorgon");
    planets[*planet_count].distance_from_earth = 4.2;
    strcpy(planets[*planet_count].description, "A vibrant blue planet with strange flora.");
    planets[*planet_count].discovered = 0; (*planet_count)++;

    strcpy(planets[*planet_count].name, "Xylox");
    planets[*planet_count].distance_from_earth = 7.9;
    strcpy(planets[*planet_count].description, "A gas giant with swirling clouds and storms.");
    planets[*planet_count].discovered = 0; (*planet_count)++;

    strcpy(planets[*planet_count].name, "Vortan");
    planets[*planet_count].distance_from_earth = 3.1;
    strcpy(planets[*planet_count].description, "A rocky planet rich in minerals.");
    planets[*planet_count].discovered = 0; (*planet_count)++;

    strcpy(planets[*planet_count].name, "Triton");
    planets[*planet_count].distance_from_earth = 8.5;
    strcpy(planets[*planet_count].description, "An icy planet with potential for life.");
    planets[*planet_count].discovered = 0; (*planet_count)++;
}

void explore_planet(Explorer *explorer, Planet *planet) {
    if (explorer->energy_level <= 0) {
        printf("%s has no energy to explore!\n", explorer->name);
        return;
    }
    
    explorer->energy_level -= 20.0; // Assuming each exploration costs 20% energy
    explorer->exploration_count++;
    planet->discovered = 1;

    printf("%s explored %s!\n", explorer->name, planet->name);
    display_planet_info(planet);
}

void display_planet_info(Planet *planet) {
    printf("Planet: %s\n", planet->name);
    printf("Distance from Earth: %.2f light years\n", planet->distance_from_earth);
    printf("Description: %s\n", planet->description);
    printf("Discovered: %s\n", planet->discovered ? "Yes" : "No");
}

void display_explorer_status(Explorer *explorer) {
    printf("Name: %s | Energy Level: %.2f | Explorations: %d\n",
           explorer->name, explorer->energy_level, explorer->exploration_count);
}