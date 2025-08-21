//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5
#define BOARD_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int isAlive;
} Ghost;

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void placeGhosts(char board[BOARD_SIZE][BOARD_SIZE], Ghost ghosts[], int numGhosts);
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
Position getRandomPosition();
void moveGhosts(Ghost ghosts[], int numGhosts);
int checkGameOver(Ghost ghosts[], int numGhosts);

int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    Ghost ghosts[MAX_GHOSTS];
    int gameOver = 0;
    int round = 1;

    srand(time(NULL)); // Seed the random number generator

    // Initialize the board
    initializeBoard(board);
    
    // Place ghosts on the board
    placeGhosts(board, ghosts, MAX_GHOSTS);

    while (!gameOver) {
        printf("Round %d\n", round);
        printBoard(board);
        moveGhosts(ghosts, MAX_GHOSTS);
        gameOver = checkGameOver(ghosts, MAX_GHOSTS);
        round++;
        // Delay for a moment to make it visually appealing.
        printf("Press Enter to continue...");
        getchar();
    }

    printf("Game Over! You've been caught by a ghost!\n");
    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = '.';
        }
    }
}

void placeGhosts(char board[BOARD_SIZE][BOARD_SIZE], Ghost ghosts[], int numGhosts) {
    for (int i = 0; i < numGhosts; i++) {
        ghosts[i].pos = getRandomPosition();
        ghosts[i].isAlive = 1;
        board[ghosts[i].pos.x][ghosts[i].pos.y] = 'G'; // Place ghost on board
    }
}

Position getRandomPosition() {
    Position pos;
    pos.x = rand() % BOARD_SIZE;
    pos.y = rand() % BOARD_SIZE;
    return pos;
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void moveGhosts(Ghost ghosts[], int numGhosts) {
    for (int i = 0; i < numGhosts; i++) {
        if (ghosts[i].isAlive) {
            // Move ghost randomly
            ghosts[i].pos.x += (rand() % 3) - 1; // -1, 0, or +1
            ghosts[i].pos.y += (rand() % 3) - 1;

            // Keep ghost within bounds
            if (ghosts[i].pos.x < 0) ghosts[i].pos.x = 0;
            if (ghosts[i].pos.x >= BOARD_SIZE) ghosts[i].pos.x = BOARD_SIZE - 1;
            if (ghosts[i].pos.y < 0) ghosts[i].pos.y = 0;
            if (ghosts[i].pos.y >= BOARD_SIZE) ghosts[i].pos.y = BOARD_SIZE - 1;
        }
    }
}

int checkGameOver(Ghost ghosts[], int numGhosts) {
    for (int i = 0; i < numGhosts; i++) {
        if (ghosts[i].isAlive) {
            return 1; // Game is not over, ghost is still alive
        }
    }
    return 0; // All ghosts are caught
}