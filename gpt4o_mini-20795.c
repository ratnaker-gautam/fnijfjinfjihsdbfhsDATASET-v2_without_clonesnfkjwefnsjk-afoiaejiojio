//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_COMMANDS 10
#define MAX_NAME_LENGTH 30

// Struct to hold information about each planet
typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[100];
    int resources; // Resource value
} Planet;

// A struct to hold player information
typedef struct {
    char name[MAX_NAME_LENGTH];
    int fuel;
    int resources_collected;
} Player;

// Function prototypes
void initializePlanets(Planet planets[], int size);
void displayPlanets(const Planet planets[], int size);
void travelToPlanet(Player *player, Planet *planet);
void collectResources(Player *player, Planet *planet);
void displayStatus(const Player *player);

int main() {
    srand(time(NULL)); // Seed for random number generation
    Player player;
    Planet planets[MAX_PLANETS];
    char command[MAX_NAME_LENGTH];

    // Initialize player
    printf("Enter your spaceship name: ");
    fgets(player.name, MAX_NAME_LENGTH, stdin);
    player.name[strcspn(player.name, "\n")] = 0; // Remove new line character
    player.fuel = 100;
    player.resources_collected = 0;

    // Initialize planets
    initializePlanets(planets, MAX_PLANETS);

    printf("Welcome aboard the spaceship, %s!\n", player.name);
    printf("You have %d units of fuel.\n", player.fuel);

    while (1) {
        printf("\nAvailable commands: travel, collect, status, quit\n");
        printf("Enter a command: ");
        fgets(command, MAX_NAME_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove new line character

        if (strcmp(command, "travel") == 0) {
            displayPlanets(planets, MAX_PLANETS);
            int planet_choice;
            printf("Choose a planet to travel to (0-%d): ", MAX_PLANETS - 1);
            scanf("%d", &planet_choice);
            getchar(); // Consume newline character

            if (planet_choice >= 0 && planet_choice < MAX_PLANETS) {
                travelToPlanet(&player, &planets[planet_choice]);
            } else {
                printf("Invalid planet choice!\n");
            }
        } else if (strcmp(command, "collect") == 0) {
            int planet_choice;
            printf("Which planet would you like to collect resources from? (0-%d): ", MAX_PLANETS - 1);
            scanf("%d", &planet_choice);
            getchar(); // Consume newline character

            if (planet_choice >= 0 && planet_choice < MAX_PLANETS) {
                collectResources(&player, &planets[planet_choice]);
            } else {
                printf("Invalid planet choice!\n");
            }
        } else if (strcmp(command, "status") == 0) {
            displayStatus(&player);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing, %s. Safe travels!\n", player.name);
            break;
        } else {
            printf("Unknown command. Try again.\n");
        }
    }

    return 0;
}

// Function to initialize the planets with random values
void initializePlanets(Planet planets[], int size) {
    const char *names[MAX_PLANETS] = {"Ziron", "Aquila", "Draxus", "Elara", "Vortex"};
    const char *descriptions[MAX_PLANETS] = {
        "A rocky planet with harsh storms.",
        "A lush world filled with exotic flora.",
        "The capital of intergalactic trade.",
        "Home to a peaceful race of aliens.",
        "A gas giant with mesmerizing colors."
    };

    for (int i = 0; i < size; i++) {
        strcpy(planets[i].name, names[i]);
        strcpy(planets[i].description, descriptions[i]);
        planets[i].resources = rand() % 50 + 10; // Random resources between 10 and 60
    }
}

// Function to display available planets
void displayPlanets(const Planet planets[], int size) {
    printf("Available Planets:\n");
    for (int i = 0; i < size; i++) {
        printf("%d: %s - %s (Resources: %d)\n", i, planets[i].name, planets[i].description, planets[i].resources);
    }
}

// Function to travel to a specific planet
void travelToPlanet(Player *player, Planet *planet) {
    if (player->fuel <= 0) {
        printf("You don't have enough fuel to travel!\n");
    } else {
        printf("Traveling to %s...\n", planet->name);
        player->fuel -= 20; // Travel costs 20 fuel units
        printf("You have traveled to %s!\n", planet->name);
    }
}

// Function to collect resources from a planet
void collectResources(Player *player, Planet *planet) {
    if (player->fuel <= 0) {
        printf("You don't have enough fuel to collect resources!\n");
    } else {
        int collected = rand() % planet->resources + 1; // Collect a random amount of resources
        player->resources_collected += collected;
        planet->resources -= collected; // Decrease the planet's resources
        player->fuel -= 10; // Collecting resources costs 10 fuel units
        printf("You collected %d resources from %s!\n", collected, planet->name);
    }
}

// Function to display player status
void displayStatus(const Player *player) {
    printf("Player: %s\n", player->name);
    printf("Fuel: %d\n", player->fuel);
    printf("Resources collected: %d\n", player->resources_collected);
}