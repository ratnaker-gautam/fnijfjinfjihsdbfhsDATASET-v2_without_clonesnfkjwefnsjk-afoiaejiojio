//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants for the game
#define SIZE 10
#define EMPTY ' '
#define OBSTACLE '#'
#define ROMEO 'R'
#define JULIET 'J'
#define ITEM 'I'

// Function declarations
void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE], int romeoX, int romeoY, int julietX, int julietY);
void placeObstacles(char board[SIZE][SIZE]);
void placeItem(char board[SIZE][SIZE]);
int moveCharacter(int *x, int *y, char direction, char board[SIZE][SIZE]);
int isGameOver(int romeoX, int romeoY, int julietX, int julietY);
void collectItem(int x, int y, char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    int romeoX = 0, romeoY = 0;    // Romeo's starting position
    int julietX = SIZE - 1, julietY = SIZE - 1; // Juliet's starting position
    char direction;
    int gameOver = 0;

    srand(time(NULL)); // Seed for random obstacle and item placement
    initializeBoard(board);
    placeObstacles(board);
    placeItem(board);

    while (!gameOver) {
        printBoard(board, romeoX, romeoY, julietX, julietY);
        printf("Romeo, enter your move (w/a/s/d): ");
        scanf(" %c", &direction);

        if (moveCharacter(&romeoX, &romeoY, direction, board) == 1) {
            collectItem(romeoX, romeoY, board);
        }

        // Move Juliet randomly
        direction = "wasd"[rand() % 4];
        moveCharacter(&julietX, &julietY, direction, board);

        // Check if the game is over
        gameOver = isGameOver(romeoX, romeoY, julietX, julietY);
    }

    printBoard(board, romeoX, romeoY, julietX, julietY);
    printf("The star-crossed lovers have met! The game is over.\n");
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;  // Fill the board with empty spaces
        }
    }
}

void printBoard(char board[SIZE][SIZE], int romeoX, int romeoY, int julietX, int julietY) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == romeoX && j == romeoY) {
                printf("%c ", ROMEO);
            } else if (i == julietX && j == julietY) {
                printf("%c ", JULIET);
            } else {
                printf("%c ", board[i][j]);
            }
        }
        printf("\n");
    }
}

void placeObstacles(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 5 == 0) {  // 20% chance to place an obstacle
                board[i][j] = OBSTACLE;
            }
        }
    }
}

void placeItem(char board[SIZE][SIZE]) {
    int itemX, itemY;
    do {
        itemX = rand() % SIZE;
        itemY = rand() % SIZE;
    } while (board[itemX][itemY] != EMPTY);
    
    board[itemX][itemY] = ITEM;  // Place an item on the board
}

int moveCharacter(int *x, int *y, char direction, char board[SIZE][SIZE]) {
    int newX = *x, newY = *y;

    if (direction == 'w') newX--;
    else if (direction == 's') newX++;
    else if (direction == 'a') newY--;
    else if (direction == 'd') newY++;

    // Check bounds and obstacles
    if (newX >= 0 && newX < SIZE && newY >= 0 && newY < SIZE && board[newX][newY] != OBSTACLE) {
        *x = newX;
        *y = newY;
        return 1;
    }
    return 0; // Move was invalid
}

int isGameOver(int romeoX, int romeoY, int julietX, int julietY) {
    return romeoX == julietX && romeoY == julietY; // Check for meeting
}

void collectItem(int x, int y, char board[SIZE][SIZE]) {
    if (board[x][y] == ITEM) {
        printf("Romeo collects a token of love!\n");
        board[x][y] = EMPTY; // Remove the item after collecting
    }
}