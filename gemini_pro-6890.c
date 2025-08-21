//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

// Screen dimensions
#define WIDTH 80
#define HEIGHT 24

// Player and enemy positions
int playerX = WIDTH / 2;
int playerY = HEIGHT / 2;
int enemyX = 0;
int enemyY = 0;

// Player and enemy scores
int playerScore = 0;
int enemyScore = 0;

// Game state
enum GameState {
    START,
    RUNNING,
    GAME_OVER
};
enum GameState gameState = START;

// Function prototypes
void initGame();
void drawScreen();
void updateGame();
void handleInput();
void checkCollisions();
void endGame();
void resetGame();

// Main game loop
int main() {
    // Initialize the game
    initGame();

    // Main game loop
    while (gameState != GAME_OVER) {
        // Draw the screen
        drawScreen();

        // Update the game state
        updateGame();

        // Handle user input
        handleInput();

        // Check for collisions
        checkCollisions();
    }

    // End the game
    endGame();

    return 0;
}

// Initialize the game
void initGame() {
    // Reset the player and enemy positions
    playerX = WIDTH / 2;
    playerY = HEIGHT / 2;
    enemyX = 0;
    enemyY = 0;

    // Reset the player and enemy scores
    playerScore = 0;
    enemyScore = 0;

    // Set the game state to START
    gameState = START;
}

// Draw the screen
void drawScreen() {
    // Clear the screen
    system("clear");

    // Draw the border
    for (int i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");

    // Draw the player and enemy
    for (int i = 0; i < HEIGHT; i++) {
        printf("#");
        for (int j = 0; j < WIDTH; j++) {
            if (i == playerY && j == playerX) {
                printf("@");
            } else if (i == enemyY && j == enemyX) {
                printf("E");
            } else {
                printf(" ");
            }
        }
        printf("#\n");
    }

    // Draw the border
    for (int i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");

    // Draw the score
    printf("Player: %d\n", playerScore);
    printf("Enemy: %d\n", enemyScore);
}

// Update the game state
void updateGame() {
    // Move the enemy
    if (enemyX < playerX) {
        enemyX++;
    } else if (enemyX > playerX) {
        enemyX--;
    }

    if (enemyY < playerY) {
        enemyY++;
    } else if (enemyY > playerY) {
        enemyY--;
    }
}

// Handle user input
void handleInput() {
    // Get the user's input
    char input = getchar();

    // Move the player
    switch (input) {
        case 'w':
            if (playerY > 0) {
                playerY--;
            }
            break;
        case 's':
            if (playerY < HEIGHT - 1) {
                playerY++;
            }
            break;
        case 'a':
            if (playerX > 0) {
                playerX--;
            }
            break;
        case 'd':
            if (playerX < WIDTH - 1) {
                playerX++;
            }
            break;
        case 'q':
            gameState = GAME_OVER;
            break;
    }
}

// Check for collisions
void checkCollisions() {
    // Check if the player and enemy have collided
    if (playerX == enemyX && playerY == enemyY) {
        // Increment the player's score
        playerScore++;

        // Reset the enemy's position
        enemyX = 0;
        enemyY = 0;
    }
}

// End the game
void endGame() {
    // Print the final score
    printf("Game over!\n");
    printf("Player: %d\n", playerScore);
    printf("Enemy: %d\n", enemyScore);

    // Wait for the user to press any key
    getchar();
}

// Reset the game
void resetGame() {
    // Initialize the game
    initGame();

    // Start the game
    gameState = RUNNING;
}