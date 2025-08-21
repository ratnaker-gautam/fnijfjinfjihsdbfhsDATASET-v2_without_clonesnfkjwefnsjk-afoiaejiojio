//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_NAME_LENGTH 30
#define INPUT_BUFFER 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[150];
    int has_quest;
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int credits;
} Player;

void initPlanets(Planet planets[]) {
    strcpy(planets[0].name, "Zyphos");
    strcpy(planets[0].description, "A planet filled with blue crystals and strange creatures.");
    planets[0].has_quest = 1;

    strcpy(planets[1].name, "Kalanthia");
    strcpy(planets[1].description, "An icy world known for its powerful artifacts.");
    planets[1].has_quest = 0;

    strcpy(planets[2].name, "Vortex Prime");
    strcpy(planets[2].description, "A chaotic planet with swirling storms and hidden treasures.");
    planets[2].has_quest = 1;

    strcpy(planets[3].name, "Elysium");
    strcpy(planets[3].description, "A lush, paradise-like planet inhabited by friendly aliens.");
    planets[3].has_quest = 0;

    strcpy(planets[4].name, "Dreadworld");
    strcpy(planets[4].description, "A dark planet shrouded in mystery and danger.");
    planets[4].has_quest = 1;
}

void printPlanets(Planet planets[], int count) {
    printf("\nAvailable Planets:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - %s\n", i + 1, planets[i].name, planets[i].description);
    }
}

int getPlayerChoice() {
    int choice;
    printf("Enter the number of the planet you want to explore: ");
    scanf("%d", &choice);
    return choice - 1; // Adjusting for zero-based index
}

void explorePlanet(Player *player, Planet *planet) {
    if (planet->has_quest) {
        printf("\nYou've arrived at %s!\n", planet->name);
        printf("Here, you can embark on a quest to earn some credits!\n");
        printf("Do you accept the quest? (1 - Yes, 0 - No): ");
        
        int accept;
        scanf("%d", &accept);
        
        if (accept) {
            printf("Quest accepted! You gain 100 credits!\n");
            player->credits += 100;
        } else {
            printf("You chose not to accept the quest. Maybe next time!\n");
        }
    } else {
        printf("\nYou've arrived at %s.\n", planet->name);
        printf("There's nothing much to do here. Time to move on!\n");
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    Player player;

    // Initialize the player
    printf("Welcome to the Space Adventure Game!\n");
    printf("Enter your character name: ");
    fgets(player.name, MAX_NAME_LENGTH, stdin);
    player.name[strcspn(player.name, "\n")] = 0; // Remove newline character

    player.credits = 0;

    // Initialize the planets
    initPlanets(planets);

    while (1) {
        printPlanets(planets, MAX_PLANETS);
        
        int choice = getPlayerChoice();

        if (choice < 0 || choice >= MAX_PLANETS) {
            printf("Invalid choice, please select a valid planet.\n");
            continue;
        }

        explorePlanet(&player, &planets[choice]);

        printf("\nYou now have %d credits.\n", player.credits);
        printf("Do you want to explore another planet? (1 - Yes, 0 - No): ");
        
        int continueExploring;
        scanf("%d", &continueExploring);
        
        if (!continueExploring) {
            break;
        }
    }

    printf("Thank you for playing, %s! You leave the game with %d credits.\n", player.name, player.credits);
    return 0;
}