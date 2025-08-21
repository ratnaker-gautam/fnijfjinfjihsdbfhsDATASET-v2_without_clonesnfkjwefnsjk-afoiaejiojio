//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define TREASURE 'T'
#define OBSTACLE 'X'
#define EMPTY ' '
#define PLAYER 'P'
#define BONUS 'B'

void initializeBoard(char board[SIZE][SIZE]);
void placeTreasures(char board[SIZE][SIZE], int count);
void placeObstacles(char board[SIZE][SIZE], int count);
void placeBonuses(char board[SIZE][SIZE], int count);
void printBoard(char board[SIZE][SIZE], int playerX, int playerY);
int movePlayer(char board[SIZE][SIZE], int *playerX, int *playerY, char direction);
int checkGameStatus(char board[SIZE][SIZE], int treasuresFound);

int main() {
    char board[SIZE][SIZE];
    int playerX = 0, playerY = 0;
    int treasuresFound = 0;
    char move;

    srand(time(NULL));
    initializeBoard(board);
    placeTreasures(board, 3);
    placeObstacles(board, 5);
    placeBonuses(board, 2);

    while (1) {
        printBoard(board, playerX, playerY);
        printf("Treasure Found: %d | Enter move (W/A/S/D): ", treasuresFound);
        scanf(" %c", &move);

        if (movePlayer(board, &playerX, &playerY, move)) {
            if (board[playerX][playerY] == TREASURE) {
                treasuresFound++;
                board[playerX][playerY] = EMPTY; // Clear the treasure after finding
            }
            if (board[playerX][playerY] == BONUS) {
                printf("You found a bonus!\n");
                // Bonus could result in additional treasures found, here we just print
            }
        }

        if (checkGameStatus(board, treasuresFound)) {
            printf("You found all treasures! Game Over!\n");
            break;
        }
    }

    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void placeTreasures(char board[SIZE][SIZE], int count) {
    for (int i = 0; i < count; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] != EMPTY);
        board[x][y] = TREASURE;
    }
}

void placeObstacles(char board[SIZE][SIZE], int count) {
    for (int i = 0; i < count; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] != EMPTY);
        board[x][y] = OBSTACLE;
    }
}

void placeBonuses(char board[SIZE][SIZE], int count) {
    for (int i = 0; i < count; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] != EMPTY);
        board[x][y] = BONUS;
    }
}

void printBoard(char board[SIZE][SIZE], int playerX, int playerY) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == playerX && j == playerY) {
                printf(" %c ", PLAYER);
            } else {
                printf(" %c ", board[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

int movePlayer(char board[SIZE][SIZE], int *playerX, int *playerY, char direction) {
    int newX = *playerX, newY = *playerY;

    switch (direction) {
        case 'W': newX--; break;
        case 'A': newY--; break;
        case 'S': newX++; break;
        case 'D': newY++; break;
        default: printf("Invalid move. Use W/A/S/D.\n"); return 0;
    }

    if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
        printf("Move out of bounds!\n");
        return 0;
    }

    if (board[newX][newY] == OBSTACLE) {
        printf("You hit an obstacle!\n");
        return 0;
    }

    *playerX = newX;
    *playerY = newY;
    return 1;
}

int checkGameStatus(char board[SIZE][SIZE], int treasuresFound) {
    // The condition can be modified to distinguish between total treasures and the found ones.
    return treasuresFound >= 3;  // Assume there are always 3 treasures for simplicity
}