//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMMAND_SIZE 100
#define MAX_PLANETS 5
#define MAX_SHIPS 3
#define MAX_CARGO_SIZE 10

typedef struct {
    char name[30];
    char type[20];
    int resources;
} Planet;

typedef struct {
    char name[30];
    int cargo[MAX_CARGO_SIZE];
    int cargo_count;
} Ship;

void initialize_planets(Planet planets[]) {
    strcpy(planets[0].name, "Zyphor");
    strcpy(planets[0].type, "Desert");
    planets[0].resources = 100;

    strcpy(planets[1].name, "Glimmer");
    strcpy(planets[1].type, "Gas Giant");
    planets[1].resources = 200;

    strcpy(planets[2].name, "Xandar");
    strcpy(planets[2].type, "Ocean");
    planets[2].resources = 150;

    strcpy(planets[3].name, "Vepras");
    strcpy(planets[3].type, "Mountainous");
    planets[3].resources = 120;

    strcpy(planets[4].name, "Cyllene");
    strcpy(planets[4].type, "Forest");
    planets[4].resources = 180;
}

void initialize_ships(Ship ships[]) {
    strcpy(ships[0].name, "Star Stream");
    ships[0].cargo_count = 0;

    strcpy(ships[1].name, "Nebula Runner");
    ships[1].cargo_count = 0;

    strcpy(ships[2].name, "Void Voyager");
    ships[2].cargo_count = 0;
}

void display_planets(Planet planets[], int count) {
    printf("Planets in the Galaxy:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s - %s (Resources: %d)\n", i + 1, planets[i].name, planets[i].type, planets[i].resources);
    }
}

void display_ships(Ship ships[], int count) {
    printf("Your Ships:\n");
    for (int i = 0; i < count; i++) {
        printf("%s (Cargo Count: %d)\n", ships[i].name, ships[i].cargo_count);
    }
}

void travel_to_planet(Ship *ship, Planet *planet) {
    printf("Traveling to %s...\n", planet->name);
    sleep(2);
    printf("Arrived at %s!\n", planet->name);
}

void gather_resources(Ship *ship, Planet *planet) {
    if (ship->cargo_count < MAX_CARGO_SIZE) {
        printf("Gathering resources from %s...\n", planet->name);
        sleep(2);
        ship->cargo[ship->cargo_count] = planet->resources;
        ship->cargo_count++;
        planet->resources = 0; 
        printf("Resources gathered! Cargo now at %d.\n", ship->cargo_count);
    } else {
        printf("Cargo hold is full, cannot gather more resources!\n");
    }
}

void execute_command(char *command, Ship ships[], Planet planets[], int ship_count, int planet_count) {
    if (strcmp(command, "list planets") == 0) {
        display_planets(planets, planet_count);
    } else if (strcmp(command, "list ships") == 0) {
        display_ships(ships, ship_count);
    } else if (strncmp(command, "travel to ", 11) == 0) {
        int planet_index = atoi(command + 11) - 1;
        if (planet_index >= 0 && planet_index < planet_count) {
            travel_to_planet(&ships[0], &planets[planet_index]);
        } else {
            printf("Invalid planet number!\n");
        }
    } else if (strcmp(command, "gather resources") == 0) {
        gather_resources(&ships[0], &planets[0]);
    } else {
        printf("Unknown command.\n");
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    Ship ships[MAX_SHIPS];
    char command[MAX_COMMAND_SIZE];
    int game_running = 1;

    initialize_planets(planets);
    initialize_ships(ships);

    printf("Welcome to the Space Adventure!\n");

    while (game_running) {
        printf("\nEnter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline

        if (strcmp(command, "exit") == 0) {
            game_running = 0;
        } else {
            execute_command(command, ships, planets, MAX_SHIPS, MAX_PLANETS);
        }
    }

    printf("Thank you for playing Space Adventure!\n");
    return 0;
}