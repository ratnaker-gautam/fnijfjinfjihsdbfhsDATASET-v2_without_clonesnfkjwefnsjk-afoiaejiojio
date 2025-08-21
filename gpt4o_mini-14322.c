//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_ENEMIES 5
#define MAX_NAME_LENGTH 20
#define MAP_SIZE 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attackPower;
    int position;
} Player;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attackPower;
    int position;
} Enemy;

void initializePlayer(Player *player) {
    strcpy(player->name, "Space Warrior");
    player->health = 100;
    player->attackPower = 20;
    player->position = 0;
}

void createEnemies(Enemy enemies[], int count) {
    const char *enemyNames[] = {"Zorgon", "Xenon", "Trogg", "Kryptid", "Blip"};
    for (int i = 0; i < count; i++) {
        strcpy(enemies[i].name, enemyNames[i]);
        enemies[i].health = 50 + rand() % 51;  // Health from 50 to 100
        enemies[i].attackPower = 5 + rand() % 16; // Attack power from 5 to 20
        enemies[i].position = i + 1;  // Position on the map
    }
}

void displayStatus(Player *player) {
    printf("\n=== Player Status ===\n");
    printf("Name: %s\n", player->name);
    printf("Health: %d\n", player->health);
    printf("Attack Power: %d\n", player->attackPower);
    printf("Position: %d\n", player->position);
}

void displayEnemies(Enemy enemies[], int count) {
    printf("\n=== Enemies in the vicinity ===\n");
    for (int i = 0; i < count; i++) {
        printf("Enemy: %s | Health: %d | Attack Power: %d | Position: %d\n",
               enemies[i].name, enemies[i].health, enemies[i].attackPower, enemies[i].position);
    }
}

void attack(Player *player, Enemy *enemy) {
    enemy->health -= player->attackPower;
    printf("%s attacks %s for %d damage!\n", player->name, enemy->name, player->attackPower);
    if (enemy->health <= 0) {
        printf("%s has been defeated!\n", enemy->name);
    } 
}

void enemyAttack(Player *player, Enemy *enemy) {
    player->health -= enemy->attackPower;
    printf("%s attacks %s for %d damage!\n", enemy->name, player->name, enemy->attackPower);
}

int main() {
    srand(time(NULL));
    Player player;
    initializePlayer(&player);

    Enemy enemies[MAX_ENEMIES];
    createEnemies(enemies, MAX_ENEMIES);

    char command[10];
    int enemyIndex;

    while (player.health > 0) {
        displayStatus(&player);
        displayEnemies(enemies, MAX_ENEMIES);

        printf("\nEnter command (attack <enemy_index> / move <number> / exit): ");
        scanf("%s", command);

        if (strcmp(command, "attack") == 0) {
            scanf("%d", &enemyIndex);
            if (enemyIndex >= 0 && enemyIndex < MAX_ENEMIES && enemies[enemyIndex].health > 0) {
                attack(&player, &enemies[enemyIndex]);
                if (enemies[enemyIndex].health > 0) {
                    enemyAttack(&player, &enemies[enemyIndex]);
                }
            } else {
                printf("Invalid enemy index or enemy is already defeated.\n");
            }
        } else if (strcmp(command, "move") == 0) {
            int steps;
            scanf("%d", &steps);
            if (player.position + steps < MAP_SIZE) {
                player.position += steps;
                printf("%s moves forward %d steps. Current position: %d\n", player.name, steps, player.position);
            } else {
                printf("Cannot move beyond the map's edge.\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Thank you for playing!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }

        if (player.health <= 0) {
            printf("You have been defeated! Game over.\n");
            break;
        }
    }

    return 0;
}