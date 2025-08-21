//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_MONSTERS 5
#define MAX_TREASURES 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[20];
    int health;
    int attack;
} Monster;

typedef struct {
    char name[20];
    int value;
} Treasure;

typedef struct {
    char playerName[MAX_NAME_LENGTH];
    int health;
    int treasureCount;
} Player;

void initializeMonsters(Monster monsters[]) {
    strcpy(monsters[0].name, "Goblin");
    monsters[0].health = 30;
    monsters[0].attack = 10;

    strcpy(monsters[1].name, "Orc");
    monsters[1].health = 50;
    monsters[1].attack = 15;

    strcpy(monsters[2].name, "Zombie");
    monsters[2].health = 20;
    monsters[2].attack = 8;

    strcpy(monsters[3].name, "Troll");
    monsters[3].health = 60;
    monsters[3].attack = 20;

    strcpy(monsters[4].name, "Dragon");
    monsters[4].health = 100;
    monsters[4].attack = 25;
}

void initializeTreasures(Treasure treasures[]) {
    strcpy(treasures[0].name, "Gold Coin");
    treasures[0].value = 10;

    strcpy(treasures[1].name, "Silver Ring");
    treasures[1].value = 50;

    strcpy(treasures[2].name, "Diamond");
    treasures[2].value = 100;

    strcpy(treasures[3].name, "Emerald");
    treasures[3].value = 75;

    strcpy(treasures[4].name, "Ancient Artifact");
    treasures[4].value = 150;
}

void displayStatus(Player player) {
    printf("\nPlayer: %s\n", player.playerName);
    printf("Health: %d\n", player.health);
    printf("Treasures Collected: %d\n", player.treasureCount);
}

void encounterMonster(Player* player, Monster* monster) {
    printf("\nYou encountered a %s!\n", monster->name);
    while (player->health > 0 && monster->health > 0) {
        printf("Monster attacks! You lost %d health.\n", monster->attack);
        player->health -= monster->attack;

        if (player->health <= 0) {
            printf("You have been defeated by %s!\n", monster->name);
            return;
        }

        printf("You attack the %s! It lost %d health.\n", monster->name, player->health / 2);
        monster->health -= player->health / 2;

        if (monster->health <= 0) {
            printf("You defeated the %s!\n", monster->name);
            return;
        }
    }
}

void findTreasure(Player* player, Treasure* treasure) {
    printf("\nYou found a %s worth %d gold!\n", treasure->name, treasure->value);
    player->treasureCount += treasure->value;
}

int main() {
    srand(time(0));
    Player player;
    Monster monsters[MAX_MONSTERS];
    Treasure treasures[MAX_TREASURES];

    initializeMonsters(monsters);
    initializeTreasures(treasures);

    printf("Enter your player name: ");
    fgets(player.playerName, MAX_NAME_LENGTH, stdin);
    player.playerName[strcspn(player.playerName, "\n")] = '\0'; // Remove newline
    player.health = 100;
    player.treasureCount = 0;

    int action;

    while (player.health > 0) {
        displayStatus(player);
        printf("\nWhat would you like to do?\n");
        printf("1. Explore\n");
        printf("2. Exit Game\n");
        printf("Choose an action: ");
        scanf("%d", &action);

        if (action == 1) {
            int encounter = rand() % 2; // Randomly may encounter monster or treasure
            if (encounter) {
                int monsterIndex = rand() % MAX_MONSTERS;
                encounterMonster(&player, &monsters[monsterIndex]);
            } else {
                int treasureIndex = rand() % MAX_TREASURES;
                findTreasure(&player, &treasures[treasureIndex]);
            }
        } else if (action == 2) {
            printf("Thank you for playing, %s! Your final treasures collected: %d\n", player.playerName, player.treasureCount);
            break;
        } else {
            printf("Invalid action! Please choose again.\n");
        }
    }

    if (player.health <= 0) {
        printf("Game Over. You did not survive the dungeon.\n");
    }

    return 0;
}