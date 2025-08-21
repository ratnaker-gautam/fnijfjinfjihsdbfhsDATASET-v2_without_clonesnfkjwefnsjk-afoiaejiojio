//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAP_SIZE 5
#define MAX_ENEMIES 3

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int health;
    char name[20];
} Enemy;

void initPlayer(Player* player) {
    player->x = 0;
    player->y = 0;
}

void initEnemies(Enemy enemies[], int count) {
    const char* enemyNames[] = {"Goblin", "Orc", "Troll"};
    for (int i = 0; i < count; i++) {
        enemies[i].x = rand() % MAP_SIZE;
        enemies[i].y = rand() % MAP_SIZE;
        enemies[i].health = 10;
        strncpy(enemies[i].name, enemyNames[i % 3], 20);
    }
}

void displayMap(Player player, Enemy enemies[], int enemyCount) {
    printf("\nMap:\n");
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            if (i == player.x && j == player.y) {
                printf("P ");
            } else {
                int isEnemy = 0;
                for (int k = 0; k < enemyCount; k++) {
                    if (enemies[k].x == i && enemies[k].y == j) {
                        printf("E ");
                        isEnemy = 1;
                        break;
                    }
                }
                if (!isEnemy) {
                    printf(". ");
                }
            }
        }
        printf("\n");
    }
}

void movePlayer(Player* player, char direction) {
    switch (direction) {
        case 'w': player->x = (player->x > 0) ? player->x - 1 : 0; break; // Up
        case 's': player->x = (player->x < MAP_SIZE - 1) ? player->x + 1 : MAP_SIZE - 1; break; // Down
        case 'a': player->y = (player->y > 0) ? player->y - 1 : 0; break; // Left
        case 'd': player->y = (player->y < MAP_SIZE - 1) ? player->y + 1 : MAP_SIZE - 1; break; // Right
        default: printf("Invalid direction! Use 'w' for up, 's' for down, 'a' for left, 'd' for right.\n");
    }
}

int encounter(Enemy* enemy) {
    int action;
    printf("\nYou encountered a %s! Health: %d\n", enemy->name, enemy->health);
    printf("Choose your action:\n1. Attack\n2. Flee\n");
    scanf("%d", &action);
    
    if (action == 1) {
        enemy->health -= 5;
        printf("You attacked the %s!\n", enemy->name);
        if (enemy->health <= 0) {
            printf("You defeated the %s!\n", enemy->name);
            return 1; // Enemy defeated
        }
    } else if (action == 2) {
        printf("You fled from the %s!\n", enemy->name);
        return 0; // Fled
    } else {
        printf("Invalid action!\n");
    }
    return -1; // Continue to next turn
}

int main() {
    srand(time(NULL));

    Player player;
    Enemy enemies[MAX_ENEMIES];
    int enemyCount = MAX_ENEMIES;
    int gameRunning = 1;

    initPlayer(&player);
    initEnemies(enemies, enemyCount);

    while (gameRunning) {
        displayMap(player, enemies, enemyCount);

        char input;
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &input);
        movePlayer(&player, input);

        for (int i = 0; i < enemyCount; i++) {
            if (player.x == enemies[i].x && player.y == enemies[i].y && enemies[i].health > 0) {
                int result = encounter(&enemies[i]);
                if (result == 1) {
                    enemies[i].health = 0; // Mark enemy as defeated
                }
                break; // One encounter at a time
            }
        }

        // Check if player wants to quit
        char quitCheck;
        printf("Do you want to continue playing? (y/n): ");
        scanf(" %c", &quitCheck);
        if (quitCheck == 'n') {
            gameRunning = 0;
        }
    }

    printf("Thank you for playing! Goodbye.\n");
    return 0;
}