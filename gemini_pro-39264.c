//GEMINI-pro DATASET v1.0 Category: Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

// Define the player and enemy structures
typedef struct {
    int health;
    int attack;
    int defense;
} Player;

typedef struct {
    int health;
    int attack;
    int defense;
} Enemy;

// Create the player and enemy
Player player;
Enemy enemy;

// Initialize the player and enemy
void initPlayer() {
    player.health = 100;
    player.attack = 10;
    player.defense = 5;
}

void initEnemy() {
    enemy.health = 100;
    enemy.attack = 10;
    enemy.defense = 5;
}

// Game loop
void gameLoop() {
    while (player.health > 0 && enemy.health > 0) {
        // Player's turn
        int playerAttack = player.attack - enemy.defense;
        if (playerAttack < 0) {
            playerAttack = 0;
        }
        enemy.health -= playerAttack;

        // Enemy's turn
        int enemyAttack = enemy.attack - player.defense;
        if (enemyAttack < 0) {
            enemyAttack = 0;
        }
        player.health -= enemyAttack;
    }

    // Check who won
    if (player.health <= 0) {
        printf("You lose!\n");
    } else {
        printf("You win!\n");
    }
}

// Main function
int main() {
    // Initialize the player and enemy
    initPlayer();
    initEnemy();

    // Start the game loop
    gameLoop();

    return 0;
}