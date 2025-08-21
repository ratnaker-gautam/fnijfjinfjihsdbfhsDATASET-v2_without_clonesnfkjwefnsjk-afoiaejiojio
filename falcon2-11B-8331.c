//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define constants
#define MAX_LIVES 5
#define MAX_LEVEL 10

// Define structures
typedef struct {
    int health;
    int score;
    int lives;
    int level;
} Player;

// Define functions
void initializePlayer(Player* player) {
    player->health = 100;
    player->score = 0;
    player->lives = MAX_LIVES;
    player->level = 1;
}

void updateHealth(Player* player, int damage) {
    player->health -= damage;
    if (player->health < 0) {
        player->health = 0;
        player->lives--;
        if (player->lives == 0) {
            printf("You have lost a life.\n");
        }
    }
}

void updateScore(Player* player, int points) {
    player->score += points;
    if (player->level == MAX_LEVEL) {
        printf("Congratulations, you have reached the final level!\n");
    }
}

void printStatus(Player* player) {
    printf("Health: %d\n", player->health);
    printf("Score: %d\n", player->score);
    printf("Lives: %d\n", player->lives);
    printf("Level: %d\n", player->level);
}

int main() {
    // Create player object
    Player player;
    initializePlayer(&player);

    // Set up the game loop
    while (player.lives > 0) {
        // Get user input
        char choice;
        printf("1. Attack\n2. Defend\n3. Use item\n4. Exit\n");
        scanf(" %c", &choice);

        // Handle user input
        switch (choice) {
            case '1':
                // Attack enemy
                int damage = rand() % 10 + 1;
                updateHealth(&player, damage);
                break;
            case '2':
                // Defend against enemy
                int defense = rand() % 10 + 1;
                updateHealth(&player, defense);
                break;
            case '3':
                // Use item
                int points = rand() % 10 + 1;
                updateScore(&player, points);
                break;
            case '4':
                // Exit game
                printf("Game over.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }

        // Print status
        printStatus(&player);

        // Delay
        sleep(1);
    }

    // End game
    printf("Game over.\n");
    return 0;
}