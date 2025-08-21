//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10
#define NUM_TREASURES 5
#define NUM_TRAPS 7

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position treasures[NUM_TREASURES];
    Position traps[NUM_TRAPS];
    int foundTreasures;
} GameState;

void initializeGame(GameState *game) {
    int i, x, y;
    int occupied[GRID_SIZE][GRID_SIZE] = {0}; // To track occupied positions

    // Place treasures
    for (i = 0; i < NUM_TREASURES; i++) {
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (occupied[x][y]);
        game->treasures[i].x = x;
        game->treasures[i].y = y;
        occupied[x][y] = 1; // mark as occupied
    }

    // Place traps
    for (i = 0; i < NUM_TRAPS; i++) {
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (occupied[x][y]);
        game->traps[i].x = x;
        game->traps[i].y = y;
        occupied[x][y] = 1; // mark as occupied
    }

    game->foundTreasures = 0;
}

void printGrid(GameState *game, Position player) {
    int i, j;
    printf("\nCurrent Position: (%d, %d)\n", player.x, player.y);
    printf("Grid:\n");
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (i == player.x && j == player.y) {
                printf(" P "); // Player position
            } else {
                printf(" . "); // Empty space
            }
        }
        printf("\n");
    }
}

int checkForTreasures(GameState *game, Position player) {
    for (int i = 0; i < NUM_TREASURES; i++) {
        if (game->treasures[i].x == player.x && game->treasures[i].y == player.y) {
            game->foundTreasures++;
            printf("Treasure found! Total treasures: %d/%d\n", game->foundTreasures, NUM_TREASURES);
            return 1; // Treasure found
        }
    }
    return 0; // No treasure found
}

int checkForTraps(GameState *game, Position player) {
    for (int i = 0; i < NUM_TRAPS; i++) {
        if (game->traps[i].x == player.x && game->traps[i].y == player.y) {
            printf("You fell into a trap! Game Over.\n");
            return 1; // Trap hit
        }
    }
    return 0; // No trap hit
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    GameState game;
    Position player = {0, 0}; // Starting position of the player
    char move;
    int gameOver = 0;

    initializeGame(&game);

    printf("Welcome to the Treasure Hunt Game!\n");
    printf("Find all the treasures while avoiding the traps.\n");

    while (!gameOver) {
        printGrid(&game, player);

        printf("Enter your move (W/A/S/D to move up/left/down/right): ");
        scanf(" %c", &move);

        switch (move) {
            case 'W':
            case 'w':
                if (player.x > 0) player.x--;
                break;
            case 'A':
            case 'a':
                if (player.y > 0) player.y--;
                break;
            case 'S':
            case 's':
                if (player.x < GRID_SIZE - 1) player.x++;
                break;
            case 'D':
            case 'd':
                if (player.y < GRID_SIZE - 1) player.y++;
                break;
            default:
                printf("Invalid move! Use W/A/S/D.\n");
                continue;
        }

        if (checkForTraps(&game, player)) {
            gameOver = 1; // Game over due to trap
        } else {
            checkForTreasures(&game, player);
        }

        if (game.foundTreasures == NUM_TREASURES) {
            printf("Congratulations! You've found all the treasures!\n");
            gameOver = 1; // Game won
        }
    }

    printf("Thank you for playing!\n");
    return 0;
}