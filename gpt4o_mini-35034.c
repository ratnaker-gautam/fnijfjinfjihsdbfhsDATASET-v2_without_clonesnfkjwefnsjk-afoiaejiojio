//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Constants
#define WIDTH 20
#define HEIGHT 10
#define MAX_ENEMIES 5
#define EMPTY ' '
#define PLAYER 'P'
#define ENEMY 'E'
#define TREASURE 'T'
#define EXIT 'X'

// Struct for game state
typedef struct {
    char map[HEIGHT][WIDTH];
    int playerX;
    int playerY;
    int treasureX;
    int treasureY;
    int exitX;
    int exitY;
    int enemies[MAX_ENEMIES][2]; // Store enemies' positions
    int enemyCount;
} GameState;

// Function Prototypes
void initializeGame(GameState *state);
void printMap(GameState *state);
void movePlayer(GameState *state, char direction);
void generateEnemies(GameState *state);
void updateEnemyPositions(GameState *state);
int isGameOver(GameState *state);
int hasWon(GameState *state);

int main() {
    GameState gameState;
    char command;

    srand(time(NULL)); // Seed for random generation
    initializeGame(&gameState);

    // Game Loop
    while (1) {
        printMap(&gameState);
        if (isGameOver(&gameState)) {
            printf("You have been defeated! Game over!\n");
            break;
        }
        if (hasWon(&gameState)) {
            printf("Congratulations! You've found the treasure and exited!\n");
            break;
        }

        printf("Enter your move (WASD): ");
        command = getchar();
        getchar(); // To consume newline character

        movePlayer(&gameState, command);
        updateEnemyPositions(&gameState);
    }

    return 0;
}

void initializeGame(GameState *state) {
    memset(state->map, EMPTY, sizeof(state->map));
    
    state->playerX = 1;
    state->playerY = 1;
    state->map[state->playerY][state->playerX] = PLAYER;

    state->treasureX = rand() % (WIDTH - 2) + 1; // Treasure position
    state->treasureY = rand() % (HEIGHT - 2) + 1;
    state->map[state->treasureY][state->treasureX] = TREASURE;

    state->exitX = WIDTH - 2; // Exit position
    state->exitY = HEIGHT - 2;
    state->map[state->exitY][state->exitX] = EXIT;

    state->enemyCount = rand() % MAX_ENEMIES + 1; // Random number of enemies
    generateEnemies(state);
}

void printMap(GameState *state) {
    printf("\033[H\033[J"); // Clear screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(state->map[y][x]);
        }
        putchar('\n');
    }
    printf("Controls: W=Up, A=Left, S=Down, D=Right\n");
}

void movePlayer(GameState *state, char direction) {
    int newX = state->playerX;
    int newY = state->playerY;

    switch (direction) {
        case 'w': case 'W': newY--; break;
        case 's': case 'S': newY++; break;
        case 'a': case 'A': newX--; break;
        case 'd': case 'D': newX++; break;
        default: return; // Invalid move
    }

    // Check bounds
    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT && state->map[newY][newX] != ENEMY) {
        // Check for treasure or exit
        if (state->map[newY][newX] == TREASURE) {
            state->map[newY][newX] = EMPTY; // Collect treasure
        }
        else if (state->map[newY][newX] == EXIT) {
            return; // Exit, game won
        }

        // Move player
        state->map[state->playerY][state->playerX] = EMPTY;
        state->playerX = newX;
        state->playerY = newY;
        state->map[state->playerY][state->playerX] = PLAYER;
    }
}

void generateEnemies(GameState *state) {
    int positionFound;
    for (int i = 0; i < state->enemyCount; i++) {
        do {
            positionFound = 1;
            state->enemies[i][0] = rand() % (WIDTH - 2) + 1; // Enemy X
            state->enemies[i][1] = rand() % (HEIGHT - 2) + 1; // Enemy Y

            // Check for collision with player or other enemies
            if (state->map[state->enemies[i][1]][state->enemies[i][0]] != EMPTY) {
                positionFound = 0;
            }
        } while (!positionFound);

        state->map[state->enemies[i][1]][state->enemies[i][0]] = ENEMY;
    }
}

void updateEnemyPositions(GameState *state) {
    // For simplicity, enemies don't move in this version; can expand this logic in future versions
}

int isGameOver(GameState *state) {
    for (int i = 0; i < state->enemyCount; i++) {
        if (state->playerX == state->enemies[i][0] && state->playerY == state->enemies[i][1]) {
            return 1; // Player is defeated
        }
    }
    return 0;
}

int hasWon(GameState *state) {
    return (state->playerX == state->exitX && state->playerY == state->exitY);
}