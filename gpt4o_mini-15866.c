//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PLANETS 5
#define MAX_INPUT 100

typedef struct {
    char name[20];
    char resource[20];
    int resource_count;
} Planet;

typedef struct {
    char name[20];
    int resources_collected;
} Player;

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Zyphor");
    strcpy(planets[0].resource, "Crystals");
    planets[0].resource_count = 10;

    strcpy(planets[1].name, "Tyrion");
    strcpy(planets[1].resource, "Gas");
    planets[1].resource_count = 8;

    strcpy(planets[2].name, "Luna");
    strcpy(planets[2].resource, "Water");
    planets[2].resource_count = 5;

    strcpy(planets[3].name, "Marsia");
    strcpy(planets[3].resource, "Metals");
    planets[3].resource_count = 12;

    strcpy(planets[4].name, "Vortex");
    strcpy(planets[4].resource, "Energy Crystals");
    planets[4].resource_count = 7;
}

void display_planets(Planet planets[]) {
    printf("Planets in the Galaxy:\n");
    for (int i = 0; i < PLANETS; i++) {
        printf("[%d] %s (Available %d %s)\n", i + 1, planets[i].name, planets[i].resource_count, planets[i].resource);
    }
}

void explore_planet(Player *player, Planet *planet) {
    if (planet->resource_count > 0) {
        player->resources_collected += 1;
        planet->resource_count -= 1;
        printf("You collected a %s from %s!\n", planet->resource, planet->name);
    } else {
        printf("No resources left on %s.\n", planet->name);
    }
}

void game_loop(Player *player, Planet planets[]) {
    char input[MAX_INPUT];
    int choice;

    do {
        display_planets(planets);
        printf("Choose a planet to explore (1-%d) or 0 to exit: ", PLANETS);
        fgets(input, MAX_INPUT, stdin);
        choice = atoi(input);

        if (choice > 0 && choice <= PLANETS) {
            explore_planet(player, &planets[choice - 1]);
        } else if (choice != 0) {
            printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 0);
}

int main() {
    Planet planets[PLANETS];
    Player player;

    strcpy(player.name, "Adventurer");
    player.resources_collected = 0;

    initialize_planets(planets);

    printf("Welcome to the Space Adventure, %s!\n", player.name);
    game_loop(&player, planets);

    printf("You collected a total of %d resources during your adventure.\n", player.resources_collected);
    printf("Farewell, brave adventurer! Until we meet again among the stars!\n");

    return 0;
}