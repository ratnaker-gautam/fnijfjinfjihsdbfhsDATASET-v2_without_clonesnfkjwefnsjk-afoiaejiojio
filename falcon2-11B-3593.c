//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct to represent a Rogue-like game object
typedef struct {
    char name[100];
    int health;
    int attack;
    int defense;
} Rogue;

// Function to initialize a Rogue object
void initRogue(Rogue* rogue) {
    strcpy(rogue->name, "John");
    rogue->health = 100;
    rogue->attack = 10;
    rogue->defense = 5;
}

// Function to print a Rogue object
void printRogue(Rogue* rogue) {
    printf("Name: %s\nHealth: %d\nAttack: %d\nDefense: %d\n\n", rogue->name, rogue->health, rogue->attack, rogue->defense);
}

// Function to fight a battle between two Rogues
void fight(Rogue* player, Rogue* enemy) {
    int playerHealth = player->health;
    int enemyHealth = enemy->health;

    while (playerHealth > 0 && enemyHealth > 0) {
        printf("Player attacks!\n");
        playerHealth -= enemy->defense;
        printf("Player health: %d\n", playerHealth);

        printf("Enemy attacks!\n");
        enemyHealth -= player->defense;
        printf("Enemy health: %d\n", enemyHealth);

        if (playerHealth <= 0) {
            printf("Player defeated!\n");
            break;
        }

        if (enemyHealth <= 0) {
            printf("Enemy defeated!\n");
            break;
        }
    }

    if (playerHealth <= 0) {
        printf("Player defeated!\n");
    } else if (enemyHealth <= 0) {
        printf("Enemy defeated!\n");
    }
}

int main() {
    Rogue player;
    Rogue enemy;
    initRogue(&player);
    initRogue(&enemy);

    printf("Player:\n");
    printRogue(&player);

    printf("Enemy:\n");
    printRogue(&enemy);

    fight(&player, &enemy);

    return 0;
}