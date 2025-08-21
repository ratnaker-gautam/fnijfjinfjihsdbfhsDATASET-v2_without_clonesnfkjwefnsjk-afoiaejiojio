//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_NAMES 20
#define MAX_DESCRIPTION 100

typedef struct {
    char name[MAX_NAMES];
    char description[MAX_DESCRIPTION];
    int resources; // number of resources on the planet
} Planet;

void initialize_planets(Planet planets[], int n);
void display_planets(const Planet planets[], int n);
int explore_planet(Planet *planet);
void travel_to_planet(Planet *planet);
void gather_resources(Planet *planet);
void display_resources(int resources);

int main() {
    srand(time(NULL)); // Seed for random number generation
    Planet planets[MAX_PLANETS];
    initialize_planets(planets, MAX_PLANETS);

    char choice;
    int current_resources = 0;

    printf("Welcome to the Space Adventure!\n");

    while (1) {
        printf("\nCurrent resources: %d\n", current_resources);
        display_planets(planets, MAX_PLANETS);

        printf("Choose a planet to explore (1-%d) or 'x' to exit: ", MAX_PLANETS);
        choice = getchar();
        getchar(); // consume newline character

        if (choice == 'x') {
            printf("Thank you for playing!\n");
            break;
        } else if (choice < '1' || choice > '0' + MAX_PLANETS) {
            printf("Invalid choice! Try again.\n");
            continue;
        }

        int planet_index = choice - '1';
        travel_to_planet(&planets[planet_index]);
        int resources_found = explore_planet(&planets[planet_index]);
        current_resources += resources_found;
    }

    return 0;
}

void initialize_planets(Planet planets[], int n) {
    const char *planet_names[] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter"};
    const char *planet_descriptions[] = {
        "A small, rocky and barren planet close to the sun.",
        "A planet with a thick atmosphere and extreme heat.",
        "The blue planet that sustains life.",
        "The red planet, known for its dusty landscapes.",
        "The largest planet in our solar system, a gas giant."
    };

    for (int i = 0; i < n; i++) {
        strncpy(planets[i].name, planet_names[i], MAX_NAMES);
        strncpy(planets[i].description, planet_descriptions[i], MAX_DESCRIPTION);
        planets[i].resources = rand() % 100; // Random number of resources between 0-99
    }
}

void display_planets(const Planet planets[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d: %s - %s | Resources: %d\n", i + 1, planets[i].name, planets[i].description, planets[i].resources);
    }
}

int explore_planet(Planet *planet) {
    if (planet->resources <= 0) {
        printf("You have found no resources on %s.\n", planet->name);
        return 0;
    }

    int found_resources = rand() % (planet->resources + 1);
    printf("Exploring %s... You found %d resources!\n", planet->name, found_resources);

    // Update the planet's resources
    planet->resources -= found_resources;
    return found_resources;
}

void travel_to_planet(Planet *planet) {
    printf("Traveling to %s...\n", planet->name);
    sleep(1); // Simulate travel time
}

void display_resources(int resources) {
    printf("Total resources collected: %d\n", resources);
}