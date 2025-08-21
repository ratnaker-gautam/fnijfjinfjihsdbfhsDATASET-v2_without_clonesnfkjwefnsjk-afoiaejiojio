//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENEMIES 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
} Enemy;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int attack;
    int stealth; // Just to keep things paranoid.
} Player;

void initializeEnemy(Enemy *enemy, const char *name, int health, int attack) {
    strncpy(enemy->name, name, MAX_NAME_LENGTH - 1);
    enemy->name[MAX_NAME_LENGTH - 1] = '\0';
    enemy->health = health;
    enemy->attack = attack;
}

void initializePlayer(Player *player, const char *name, int health, int attack, int stealth) {
    strncpy(player->name, name, MAX_NAME_LENGTH - 1);
    player->name[MAX_NAME_LENGTH - 1] = '\0';
    player->health = health;
    player->attack = attack;
    player->stealth = stealth;
}

void displayStatus(Player *player, Enemy *enemies, int enemyCount) {
    printf("Player Status: \n");
    printf("Name: %s, Health: %d, Attack: %d, Stealth: %d\n", player->name, player->health, player->attack, player->stealth);
    
    printf("Enemies Status: \n");
    for (int i = 0; i < enemyCount; i++) {
        if (enemies[i].health > 0) {
            printf("Enemy %d: %s, Health: %d, Attack: %d\n", i + 1, enemies[i].name, enemies[i].health, enemies[i].attack);
        }
    }
}

int isVictory(Enemy *enemies, int enemyCount) {
    for (int i = 0; i < enemyCount; i++) {
        if (enemies[i].health > 0) {
            return 0; // Not all enemies are defeated.
        }
    }
    return 1; // All enemies are defeated.
}

void playerAttack(Player *player, Enemy *enemy) {
    printf("%s attacks %s!\n", player->name, enemy->name);
    enemy->health -= player->attack;
    if (enemy->health <= 0) {
        printf("%s has been defeated!\n", enemy->name);
    } else {
        printf("%s has %d health left.\n", enemy->name, enemy->health);
    }
}

void enemyAttack(Player *player, Enemy *enemy) {
    printf("%s attacks %s!\n", enemy->name, player->name);
    player->health -= enemy->attack;
    if (player->health <= 0) {
        printf("%s has been defeated!\n", player->name);
    } else {
        printf("%s has %d health left.\n", player->name, player->health);
    }
}

void startAdventure(Player *player, Enemy *enemies, int enemyCount) {
    printf("You've entered a dark, shadowy sector of the galaxy...\n");
    while (player->health > 0 && !isVictory(enemies, enemyCount)) {
        displayStatus(player, enemies, enemyCount);
        
        // Player's turn to attack
        for (int i = 0; i < enemyCount; i++) {
            if (enemies[i].health > 0) {
                playerAttack(player, &enemies[i]);
                break; // Only attack one enemy per turn
            }
        }
        
        // Enemies counter-attack
        for (int i = 0; i < enemyCount; i++) {
            if (enemies[i].health > 0) {
                enemyAttack(player, &enemies[i]);
                break; // Only attack one player per turn
            }
        }
    }

    if (player->health <= 0) {
        printf("You have been defeated. The galaxy will not be saved...\n");
    } else {
        printf("You've defeated all the enemies! You are victorious, for now...\n");
    }
}

int main() {
    srand(time(NULL));
    Player player;
    Enemy enemies[MAX_ENEMIES];

    initializePlayer(&player, "Paranoid Voyager", 100, 20, 10);
    
    initializeEnemy(&enemies[0], "Galactic Thief", 40, 5);
    initializeEnemy(&enemies[1], "Space Raider", 60, 10);
    initializeEnemy(&enemies[2], "Asteroid Bandit", 50, 8);
    initializeEnemy(&enemies[3], "Nebula Stalker", 55, 9);
    initializeEnemy(&enemies[4], "Dark Matter Demon", 80, 12);
    
    printf("Welcome, %s! Prepare for your mission in the dark void!\n", player.name);
    
    startAdventure(&player, enemies, MAX_ENEMIES);

    return 0;
}