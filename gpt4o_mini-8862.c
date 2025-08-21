//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define TREASURES 3
#define TRAPS 2

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE], int reveal);
int placeItem(char board[SIZE][SIZE], char item);
int movePlayer(char board[SIZE][SIZE], int *x, int *y);
int checkCell(char board[SIZE][SIZE], int x, int y, char *item);
int isGameOver(char item, int treasuresFound);
void clearScreen();

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    
    int playerTurn = 1;
    int x = 0, y = 0;
    int treasuresFound = 0;
    char itemFound;

    printf("Welcome to Treasure Hunt!\n");
    while (1) {
        clearScreen();
        printf("Player %d's turn\n", playerTurn);
        printBoard(board, 0);

        if (movePlayer(board, &x, &y) == 0) {
            printf("Invalid move. Try again.\n");
            continue;
        }

        if (checkCell(board, x, y, &itemFound)) {
            if (itemFound == 'T') {
                treasuresFound++;
                printf("You found a treasure!\n");
            } else if (itemFound == 'X') {
                printf("You hit a trap! Game over for Player %d.\n", playerTurn);
                break;
            }
        }
        
        if (isGameOver(itemFound, treasuresFound)) {
            printf("Player %d has found all treasures! Player %d wins!\n", playerTurn, 3 - playerTurn);
            break;
        }

        playerTurn = 3 - playerTurn; // Switches between player 1 and 2
    }

    printf("Game Over! Thank you for playing!\n");
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = '.';

    for (int i = 0; i < TREASURES; i++)
        placeItem(board, 'T');

    for (int i = 0; i < TRAPS; i++)
        placeItem(board, 'X');
}

void printBoard(char board[SIZE][SIZE], int reveal) {
    printf("Current board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (reveal || board[i][j] == 'P' || board[i][j] == 'T' || board[i][j] == 'X') {
                printf("%c ", board[i][j]);
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int placeItem(char board[SIZE][SIZE], char item) {
    int x, y;
    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (board[x][y] != '.');
    board[x][y] = item;
    return 1;
}

int movePlayer(char board[SIZE][SIZE], int *x, int *y) {
    int newX, newY;
    printf("Enter your move (row column): ");
    scanf("%d %d", &newX, &newY);
    newX--; // To convert from human-readable to 0-indexed
    newY--;

    if (newX < 0 || newX >= SIZE || newY < 0 || newY >= SIZE) {
        return 0; // Invalid move
    }

    board[*x][*y] = '.'; // Clear old position
    *x = newX;
    *y = newY;
    board[*x][*y] = 'P'; // Mark new position
    return 1; // Move successful
}

int checkCell(char board[SIZE][SIZE], int x, int y, char *item) {
    *item = board[x][y];
    return (*item == 'T' || *item == 'X');
}

int isGameOver(char item, int treasuresFound) {
    return (item == 'T' && treasuresFound == (TREASURES - 1));
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}