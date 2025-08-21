//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_GALAXIES 3
#define MAX_COMMAND_LENGTH 100

typedef struct {
    char name[30];
    int resources;
} Planet;

typedef struct {
    char name[30];
    Planet planets[MAX_PLANETS];
    int planet_count;
} Galaxy;

void initialize_galaxy(Galaxy *galaxy, const char *name) {
    strcpy(galaxy->name, name);
    galaxy->planet_count = 0;
}

void add_planet(Galaxy *galaxy, const char *planet_name, int resources) {
    if (galaxy->planet_count < MAX_PLANETS) {
        strcpy(galaxy->planets[galaxy->planet_count].name, planet_name);
        galaxy->planets[galaxy->planet_count].resources = resources;
        galaxy->planet_count++;
    } else {
        printf("No more planets can be added to this galaxy.\n");
    }
}

void display_galaxy(Galaxy *galaxy) {
    printf("Galaxy: %s\n", galaxy->name);
    for (int i = 0; i < galaxy->planet_count; i++) {
        printf("  Planet: %s, Resources: %d\n", galaxy->planets[i].name,
               galaxy->planets[i].resources);
    }
}

void explore_planet(Galaxy *galaxy) {
    if (galaxy->planet_count == 0) {
        printf("No planets to explore in this galaxy.\n");
        return;
    }
    int planet_index = rand() % galaxy->planet_count;
    Planet *chosen_planet = &galaxy->planets[planet_index];
    
    printf("Exploring Planet: %s\n", chosen_planet->name);
    int found_resources = rand() % (chosen_planet->resources + 1);
    printf("You discovered %d resources!\n", found_resources);
}

void command_prompt(Galaxy galaxies[], int galaxy_count) {
    char command[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter a command (explore/display/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "explore") == 0) {
            int galaxy_index = rand() % galaxy_count;
            explore_planet(&galaxies[galaxy_index]);
        } else if (strcmp(command, "display") == 0) {
            for (int i = 0; i < galaxy_count; i++) {
                display_galaxy(&galaxies[i]);
            }
        } else {
            printf("Unknown command.\n");
        }
    }
}

int main() {
    srand(time(NULL));

    Galaxy galaxies[MAX_GALAXIES];
    initialize_galaxy(&galaxies[0], "Andromeda");
    add_planet(&galaxies[0], "Blue Planet", 100);
    add_planet(&galaxies[0], "Red Planet", 80);
    
    initialize_galaxy(&galaxies[1], "Milky Way");
    add_planet(&galaxies[1], "Green Planet", 90);
    add_planet(&galaxies[1], "Yellow Planet", 75);
    
    initialize_galaxy(&galaxies[2], "Whirlpool");
    add_planet(&galaxies[2], "Purple Planet", 60);

    command_prompt(galaxies, MAX_GALAXIES);
    
    return 0;
}