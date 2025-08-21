//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5  // Size of the game board
#define EMPTY ' '
#define PLAYER 'P'
#define ENEMY 'E'
#define WALL 'W'

// Function Prototypes
void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
void placePlayer(char board[SIZE][SIZE]);
void placeEnemies(char board[SIZE][SIZE]);
void shapeShift(char board[SIZE][SIZE]);
int movePlayer(char board[SIZE][SIZE], int direction);
int checkVictory(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    int move;
    
    srand(time(NULL));
    initializeBoard(board);
    placePlayer(board);
    placeEnemies(board);
    
    printf("Welcome to the Shape Shifting Table Game!\n");
    printf("Use the following controls to move the player:\n");
    printf("1: Up, 2: Down, 3: Left, 4: Right\n");
    printf("5: Shape Shift\n");
    
    while (1) {
        printBoard(board);
        printf("Enter your move: ");
        scanf("%d", &move);
        
        if (move == 5) {
            shapeShift(board);
        } else {
            if (movePlayer(board, move) == 0) {
                printf("Invalid move!\n");
            }
        }
        
        if (checkVictory(board)) {
            printBoard(board);
            printf("Congratulations! You've won the game!\n");
            break;
        }
    }

    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == 0 || i == SIZE - 1 || j == 0 || j == SIZE - 1) {
                board[i][j] = WALL;  // Create walls
            } else {
                board[i][j] = EMPTY;  // Fill with empty spaces
            }
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void placePlayer(char board[SIZE][SIZE]) {
    board[1][1] = PLAYER;  // Place player at a starting position
}

void placeEnemies(char board[SIZE][SIZE]) {
    for (int i = 0; i < 3; i++) {
        int x, y;
        do {
            x = rand() % (SIZE - 2) + 1;
            y = rand() % (SIZE - 2) + 1;
        } while (board[x][y] != EMPTY);
        board[x][y] = ENEMY;  // Place enemies randomly
    }
}

void shapeShift(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ENEMY) {
                board[i][j] = EMPTY;  // Remove enemy
            }
        }
    }
    printf("Enemies have shifted shapes and disappeared!\n");  // Notify player
}

int movePlayer(char board[SIZE][SIZE], int direction) {
    int playerX, playerY;
    
    // Find the player's current position
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == PLAYER) {
                playerX = i;
                playerY = j;
                break;
            }
        }
    }

    int newX = playerX, newY = playerY;
    if (direction == 1) { // Up
        newX--;
    } else if (direction == 2) { // Down
        newX++;
    } else if (direction == 3) { // Left
        newY--;
    } else if (direction == 4) { // Right
        newY++;
    } else {
        return 0; // Invalid move
    }

    // Check for walls and boundaries
    if (board[newX][newY] == WALL || newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
        return 0; // Invalid move
    }

    // Move player
    board[playerX][playerY] = EMPTY;
    board[newX][newY] = PLAYER;
    return 1; // Valid move
}

int checkVictory(char board[SIZE][SIZE]) {
    // Check if player has reached a specific condition, such as collecting all enemies
    // For this case, we will win when there are no enemies left on the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ENEMY) {
                return 0; // Enemies still present, not yet won.
            }
        }
    }
    return 1; // All enemies are defeated
}