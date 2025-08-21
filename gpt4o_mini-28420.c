//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_HEALTH 100
#define MAX_ENEMIES 5
#define MAX_ACTIONS 3

typedef struct {
    char name[30];
    int health;
    int hackingSkill;
} Player;

typedef struct {
    char name[30];
    int health;
    int difficulty;
} Enemy;

void printIntro();
void initializePlayer(Player *player);
void initializeEnemies(Enemy enemies[], int count);
void displayStatus(Player player, Enemy enemies[], int enemyCount);
void performAction(Player *player, Enemy enemies[], int *enemyCount);
int hackComputer(Player *player);
void engageInCombat(Player *player, Enemy *enemy);
void cleanUpEnemies(Enemy enemies[], int *enemyCount);
int generateRandom(int min, int max);

int main() {
    Player player;
    Enemy enemies[MAX_ENEMIES];
    int enemyCount = MAX_ENEMIES;
    char choice;

    printIntro();
    initializePlayer(&player);
    initializeEnemies(enemies, enemyCount);
    
    while (player.health > 0 && enemyCount > 0) {
        displayStatus(player, enemies, enemyCount);
        performAction(&player, enemies, &enemyCount);

        if (enemyCount == 0) {
            printf("You've defeated all enemies! You are the ultimate hacktivist!\n");
            break;
        }
    }

    if (player.health <= 0) {
        printf("You have been defeated...\n");
    }

    return 0;
}

void printIntro() {
    printf("Welcome to Cyberpunk Hacktivist!\n");
    printf("In this dystopian world, will you rise against the corporations or fall into the shadows?\n");
    printf("Prepare for an adventure!\n\n");
}

void initializePlayer(Player *player) {
    strcpy(player->name, "Neon Shadow");
    player->health = MAX_HEALTH;
    player->hackingSkill = generateRandom(20, 50);
}

void initializeEnemies(Enemy enemies[], int count) {
    const char *names[] = {"Corporate Agent", "Cyber Samurai", "Net Runner", "Memory Thief", "Data Phantom"};
    for (int i = 0; i < count; i++) {
        strcpy(enemies[i].name, names[i]);
        enemies[i].health = generateRandom(30, 70);
        enemies[i].difficulty = generateRandom(1, 3);
    }
}

void displayStatus(Player player, Enemy enemies[], int enemyCount) {
    printf("\n--- Player Status ---\n");
    printf("Name: %s | Health: %d | Hacking Skill: %d\n", player.name, player.health, player.hackingSkill);
    
    printf("\n--- Enemies Status ---\n");
    for (int i = 0; i < enemyCount; i++) {
        if (enemies[i].health > 0) {
            printf("Enemy: %s | Health: %d | Difficulty: %d\n", enemies[i].name, enemies[i].health, enemies[i].difficulty);
        }
    }
}

void performAction(Player *player, Enemy enemies[], int *enemyCount) {
    int actionChoice;
    
    printf("\nChoose your action:\n");
    printf("1. Hack a computer\n");
    printf("2. Engage in combat\n");
    printf("3. Run away\n");
    printf("Enter the number of your choice: ");
    scanf("%d", &actionChoice);

    switch (actionChoice) {
        case 1:
            hackComputer(player);
            break;
        case 2:
            if (*enemyCount > 0) {
                engageInCombat(player, &enemies[0]);
            } else {
                printf("No enemies available to combat!\n");
            }
            break;
        case 3:
            printf("You have chosen to run away. The enemies will hunt you down!\n");
            player->health -= 10; // suffer some health loss
            break;
        default:
            printf("Invalid choice. Choose again.\n");
    }
}

int hackComputer(Player *player) {
    int successChance = generateRandom(1, 100);
    if (successChance <= player->hackingSkill) {
        printf("Hacking successful! You've gained data!\n");
        return 1;
    } else {
        printf("Hacking failed! The security system has alerted the guards!\n");
        player->health -= 15; // suffer health loss if failed
        return 0;
    }
}

void engageInCombat(Player *player, Enemy *enemy) {
    while (player->health > 0 && enemy->health > 0) {
        printf("You engage in combat with %s!\n", enemy->name);
        int damageToEnemy = generateRandom(5, 15);
        int damageToPlayer = generateRandom(5, 15) / enemy->difficulty;

        enemy->health -= damageToEnemy;
        player->health -= damageToPlayer;
        printf("You dealt %d damage to %s. It has %d health left.\n", damageToEnemy, enemy->name, enemy->health);
        printf("%s dealt %d damage to you. You have %d health left.\n", enemy->name, damageToPlayer, player->health);
    }

    if (enemy->health <= 0) {
        printf("You have defeated %s!\n", enemy->name);
    } else {
        printf("You were defeated by %s...\n", enemy->name);
    }
}

int generateRandom(int min, int max) {
    return rand() % (max - min + 1) + min;
}