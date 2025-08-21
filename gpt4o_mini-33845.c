//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PLAYERS 5
#define MAX_PLANETS 8

typedef struct {
    char name[20];
    char description[100];
    int distance_from_sun; // in million km
} Planet;

typedef struct {
    char playerName[20];
    int currentPlanet;
} Player;

Planet planets[MAX_PLANETS];
Player players[MAX_PLAYERS];
int playerCount = 0;

void initializePlanets() {
    strcpy(planets[0].name, "Mercury");
    strcpy(planets[0].description, "The closest planet to the Sun.");

    strcpy(planets[1].name, "Venus");
    strcpy(planets[1].description, "The second planet from the Sun, known for its thick atmosphere.");

    strcpy(planets[2].name, "Earth");
    strcpy(planets[2].description, "Our home planet, the only one known to support life.");

    strcpy(planets[3].name, "Mars");
    strcpy(planets[3].description, "The red planet, known for its dust storms and polar ice caps.");

    strcpy(planets[4].name, "Jupiter");
    strcpy(planets[4].description, "The largest planet in our solar system, known for its Great Red Spot.");

    strcpy(planets[5].name, "Saturn");
    strcpy(planets[5].description, "Famous for its stunning rings made of ice and rock.");

    strcpy(planets[6].name, "Uranus");
    strcpy(planets[6].description, "An ice giant with a distinct blue-green color.");

    strcpy(planets[7].name, "Neptune");
    strcpy(planets[7].description, "The farthest planet from the Sun, known for its deep blue color.");
}

void addPlayer() {
    if (playerCount < MAX_PLAYERS) {
        printf("Enter player name: ");
        scanf("%s", players[playerCount].playerName);
        players[playerCount].currentPlanet = -1; // Not on any planet
        playerCount++;
        printf("Player %s added to the game!\n", players[playerCount - 1].playerName);
    } else {
        printf("Maximum players reached!\n");
    }
}

void showPlanets() {
    printf("\nPlanets in the Solar System:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d: %s\n", i + 1, planets[i].name);
    }
}

void explorePlanet(Player *player) {
    int choice;
    printf("Choose a planet to explore (1-%d): ", MAX_PLANETS);
    scanf("%d", &choice);
    if (choice < 1 || choice > MAX_PLANETS) {
        printf("Invalid choice. Please try again.\n");
        return;
    }
    player->currentPlanet = choice - 1;
    printf("\nExploring %s: %s\n", planets[player->currentPlanet].name, planets[player->currentPlanet].description);
}

void displayPlayerStatus(Player *player) {
    if (player->currentPlanet >= 0) {
        printf("%s is currently exploring %s\n", player->playerName, planets[player->currentPlanet].name);
    } else {
        printf("%s is not exploring any planet.\n", player->playerName);
    }
}

int main() {
    int gameChoice;
    
    initializePlanets();

    while (true) {
        printf("\n--- Solar System Exploration Game ---\n");
        printf("1. Add Player\n2. Show Planets\n3. Explore Planet\n4. Show Player Status\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &gameChoice);

        switch (gameChoice) {
            case 1:
                addPlayer();
                break;
            case 2:
                showPlanets();
                break;
            case 3:
                for (int i = 0; i < playerCount; i++) {
                    explorePlanet(&players[i]);
                }
                break;
            case 4:
                for (int i = 0; i < playerCount; i++) {
                    displayPlayerStatus(&players[i]);
                }
                break;
            case 5:
                printf("Exiting the game. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please enter a number between 1 and 5.\n");
        }
    }
    
    return 0;
}