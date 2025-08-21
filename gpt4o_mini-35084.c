//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_MISSIONS 5
#define MAX_LENGTH 50

typedef struct {
    char name[MAX_LENGTH];
    char description[MAX_LENGTH];
    int resources;
} Planet;

typedef struct {
    char name[MAX_LENGTH];
    char objective[MAX_LENGTH];
} Mission;

typedef struct {
    Planet planets[MAX_PLANETS];
    int planet_count;
    Mission missions[MAX_MISSIONS];
    int mission_count;
} SpaceAdventure;

void initialize_game(SpaceAdventure *game) {
    game->planet_count = 0;
    game->mission_count = 0;
}

void add_planet(SpaceAdventure *game, const char *name, const char *description, int resources) {
    if (game->planet_count < MAX_PLANETS) {
        strncpy(game->planets[game->planet_count].name, name, MAX_LENGTH);
        strncpy(game->planets[game->planet_count].description, description, MAX_LENGTH);
        game->planets[game->planet_count].resources = resources;
        game->planet_count++;
    } else {
        printf("Max planet limit reached.\n");
    }
}

void add_mission(SpaceAdventure *game, const char *name, const char *objective) {
    if (game->mission_count < MAX_MISSIONS) {
        strncpy(game->missions[game->mission_count].name, name, MAX_LENGTH);
        strncpy(game->missions[game->mission_count].objective, objective, MAX_LENGTH);
        game->mission_count++;
    } else {
        printf("Max mission limit reached.\n");
    }
}

void display_planets(const SpaceAdventure *game) {
    printf("Planets in the Solar System:\n");
    for (int i = 0; i < game->planet_count; i++) {
        printf("Planet %d: %s\n", i + 1, game->planets[i].name);
        printf("Description: %s\n", game->planets[i].description);
        printf("Resources: %d\n\n", game->planets[i].resources);
    }
}

void display_missions(const SpaceAdventure *game) {
    printf("Available Missions:\n");
    for (int i = 0; i < game->mission_count; i++) {
        printf("Mission %d: %s\n", i + 1, game->missions[i].name);
        printf("Objective: %s\n\n", game->missions[i].objective);
    }
}

void simulate_mission(SpaceAdventure *game) {
    if (game->mission_count == 0) {
        printf("No missions available to simulate.\n");
        return;
    }

    int mission_index = rand() % game->mission_count;
    printf("Simulating Mission: %s\n", game->missions[mission_index].name);
    printf("Objective: %s\n", game->missions[mission_index].objective);
    
    // Simulating a random outcome
    int outcome = rand() % 2;
    if (outcome) {
        printf("Mission Successful! You gained resources from the mission.\n");
    } else {
        printf("Mission Failed! Better luck next time.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    SpaceAdventure game;
    initialize_game(&game);

    // Adding sample planets
    add_planet(&game, "Zyphor", "A water world covered with vast oceans.", 200);
    add_planet(&game, "Cirdon", "An arid planet with valuable minerals.", 150);
    add_planet(&game, "Nexis", "A lush planet with abundant flora and fauna.", 300);

    // Adding sample missions
    add_mission(&game, "Resource Extraction", "Extract resources from Zyphor.");
    add_mission(&game, "Exploration of Cirdon", "Explore the caves of Cirdon.");
    add_mission(&game, "Biodiversity Survey", "Conduct a survey on the wildlife of Nexis.");

    // Displaying planets and missions
    display_planets(&game);
    display_missions(&game);

    // Simulating a mission
    simulate_mission(&game);

    return 0;
}