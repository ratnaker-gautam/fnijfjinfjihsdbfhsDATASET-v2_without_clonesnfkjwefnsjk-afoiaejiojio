//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SPACE_MAX 5
#define ALIEN_ENCOUNTER_CHANCE 50
#define TREASURE_FOUND_CHANCE 30
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int treasures;
} Player;

typedef struct {
    char description[100];
} Planet;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].description, "a vibrant green planet with endless forests.");
    strcpy(planets[1].description, "a rocky planet filled with ancient ruins.");
    strcpy(planets[2].description, "an oceanic planet where strange sea creatures lurk.");
    strcpy(planets[3].description, "a desert planet with vast sand dunes and hidden caves.");
    strcpy(planets[4].description, "a crystal planet that sparkles under the light of two suns.");
}

void clearScreen() {
    printf("\033[H\033[J");
}

void greetUser() {
    printf("Welcome to the Space Adventure!\n");
    printf("You are about to explore the vast universe and encounter incredible sights!\n");
}

void displayPlayerStatus(Player player) {
    printf("\nPlayer: %s, Treasures Collected: %d\n", player.name, player.treasures);
}

int encounterAlien() {
    return rand() % 100 < ALIEN_ENCOUNTER_CHANCE;
}

int findTreasure() {
    return rand() % 100 < TREASURE_FOUND_CHANCE;
}

void explorePlanet(Planet planet, Player *player) {
    clearScreen();
    printf("You have landed on %s\n", planet.description);
    
    if (encounterAlien()) {
        printf("Oh no! You've encountered an alien!\n");
        printf("The alien takes you to its leader, but they just want to be friends.\n");
    } else {
        printf("The planet is peaceful, and you can freely explore!\n");
        if (findTreasure()) {
            player->treasures++;
            printf("Congratulations! You've found a hidden treasure!\n");
        } else {
            printf("Unfortunately, there are no treasures here this time.\n");
        }
    }
    printf("\n");
}

void startAdventure() {
    Player player;
    Planet planets[SPACE_MAX];
    int choice;

    clearScreen();
    initializePlanets(planets);

    printf("Enter your name, brave traveler: ");
    fgets(player.name, MAX_NAME_LENGTH, stdin);
    player.name[strcspn(player.name, "\n")] = 0; // Remove newline character
    player.treasures = 0;

    greetUser();

    while (1) {
        displayPlayerStatus(player);
        printf("Choose a planet to explore:\n");
        for (int i = 0; i < SPACE_MAX; i++) {
            printf("%d. Planet %d (%s)\n", i + 1, i + 1, planets[i].description);
        }
        printf("0. Exit Adventure\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Thank you for playing, %s! Until next time.\n", player.name);
            break;
        } else if (choice > 0 && choice <= SPACE_MAX) {
            explorePlanet(planets[choice - 1], &player);
        } else {
            printf("Invalid choice, please choose again.\n");
        }
        printf("Press enter to continue...");
        getchar(); // Clear the buffer
        getchar(); // Wait for enter
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    startAdventure();
    return 0;
}