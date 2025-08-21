//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_TREASURES 3
#define MAX_TRAPS 3

// Function Prototypes
void initializeGame(char board[SIZE][SIZE], int treasures[MAX_TREASURES][2], int traps[MAX_TRAPS][2]);
void printBoard(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE], int treasures[MAX_TREASURES][2], int traps[MAX_TRAPS][2]);
int checkForTreasure(int x, int y, int treasures[MAX_TREASURES][2]);
int checkForTrap(int x, int y, int traps[MAX_TRAPS][2]);

int main() {
    char board[SIZE][SIZE];
    int treasures[MAX_TREASURES][2];
    int traps[MAX_TRAPS][2];
    
    srand(time(NULL));  // Seed for random number generation
    initializeGame(board, treasures, traps);
    
    printf("Welcome to the Treasure Hunt Game!\n");
    printf("Your goal is to find all the treasures while avoiding traps.\n");
    printf("You can make a move by entering the coordinates (row and column) to search.\n");
    
    // Main game loop
    while (1) {
        printBoard(board);
        playerMove(board, treasures, traps);
    }
    return 0;
}

void initializeGame(char board[SIZE][SIZE], int treasures[MAX_TREASURES][2], int traps[MAX_TRAPS][2]) {
    // Initialize the board with blanks
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }
    
    // Randomly place treasures
    for (int i = 0; i < MAX_TREASURES; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] != '.');
        board[x][y] = 'T';
        treasures[i][0] = x;
        treasures[i][1] = y;
    }
    
    // Randomly place traps
    for (int i = 0; i < MAX_TRAPS; i++) {
        int x, y;
        do {
            x = rand() % SIZE;
            y = rand() % SIZE;
        } while (board[x][y] != '.');
        board[x][y] = 'X';
        traps[i][0] = x;
        traps[i][1] = y;
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void playerMove(char board[SIZE][SIZE], int treasures[MAX_TREASURES][2], int traps[MAX_TRAPS][2]) {
    int x, y;
    printf("Enter your move (row and column): ");
    scanf("%d %d", &x, &y);
    
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        printf("Invalid move! Please enter values between 0 and %d.\n", SIZE - 1);
        return;
    }

    if (board[x][y] == 'T') {
        printf("Congratulations! You found a treasure at (%d, %d)!\n", x, y);
        board[x][y] = 'F';  // Mark treasure as found
    } else if (board[x][y] == 'X') {
        printf("Oh no! You fell into a trap at (%d, %d)! Game Over.\n", x, y);
        exit(0);  // End the game
    } else if (board[x][y] == '.') {
        printf("You searched (%d, %d) but found nothing.\n", x, y);
    } else {
        printf("You already searched this spot!\n");
    }
}