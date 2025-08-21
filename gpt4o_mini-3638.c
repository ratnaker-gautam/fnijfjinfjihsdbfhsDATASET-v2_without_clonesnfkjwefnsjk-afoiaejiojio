//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_HEALTH 100
#define MAX_MONSTERS 5
#define DUNGEON_SIZE 10

typedef struct {
    int health;
    int position;
    char name[30];
} Player;

typedef struct {
    int health;
    int damage;
    char name[30];
} Monster;

void initPlayer(Player *player) {
    player->health = MAX_HEALTH;
    player->position = 0;
    strcpy(player->name, "Hero");
}

void initMonsters(Monster monsters[MAX_MONSTERS]) {
    for (int i = 0; i < MAX_MONSTERS; i++) {
        monsters[i].health = rand() % 50 + 1; // Health between 1 and 50
        monsters[i].damage = rand() % 20 + 1; // Damage between 1 and 20
        sprintf(monsters[i].name, "Monster %d", i + 1);
    }
}

void printInstructions() {
    printf("Welcome to Dungeon Escape!\n");
    printf("You need to navigate through the dungeon and find the exit.\n");
    printf("You will encounter monsters along the way. Defeat them to continue.\n");
    printf("Type 'attack' to fight or 'run' to flee from the monster.\n");
    printf("Good luck!\n");
}

void displayStatus(Player player) {
    printf("\nPlayer Health: %d\n", player.health);
    printf("Position in Dungeon: %d\n", player.position);
}

int encounterMonster(Monster *monster) {
    printf("You have encountered %s!\n", monster->name);
    return monster->health;
}

void fight(Player *player, Monster *monster) {
    printf("Attacking %s!\n", monster->name);
    while (player->health > 0 && monster->health > 0) {
        monster->health -= 20; // Fixed base damage for example
        printf("You hit %s! Remaining Health: %d\n", monster->name, monster->health);
        if (monster->health > 0) {
            player->health -= monster->damage; // Monster attacks back
            printf("%s hits you for %d damage! Your remaining health: %d\n", monster->name, monster->damage, player->health);
        }
        sleep(1); // Pause for dramatic effect
    }
    if (player->health > 0) {
        printf("You have defeated %s!\n", monster->name);
    } else {
        printf("You have been defeated by %s...\n", monster->name);
    }
}

int main() {
    srand(time(NULL));
    Player player;
    Monster monsters[MAX_MONSTERS];
    char command[10];

    initPlayer(&player);
    initMonsters(monsters);

    printInstructions();

    while (player.health > 0) {
        displayStatus(player);
        printf("Enter command (explore or exit): ");
        scanf("%s", command);

        if (strcmp(command, "explore") == 0) {
            if (player.position < DUNGEON_SIZE) {
                player.position++;
                int monsterIndex = rand() % MAX_MONSTERS;
                int monsterHealth = encounterMonster(&monsters[monsterIndex]);

                printf("Do you want to (attack/run): ");
                scanf("%s", command);
                if (strcmp(command, "attack") == 0) {
                    fight(&player, &monsters[monsterIndex]);
                } else {
                    printf("You chose to run away!\n");
                }
            } else {
                printf("You have reached the end of the dungeon! You escaped successfully!\n");
                break;
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the dungeon. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Try again.\n");
        }
    }

    if (player.health <= 0) {
        printf("Game Over! You have succumbed to the dangers of the dungeon.\n");
    }

    return 0;
}