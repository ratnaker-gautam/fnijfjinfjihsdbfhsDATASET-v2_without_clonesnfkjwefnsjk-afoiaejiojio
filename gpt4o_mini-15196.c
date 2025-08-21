//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define NUM_PLAYERS 2

void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE], int positions[NUM_PLAYERS]);
int rollDice();
int movePlayer(int position, int roll);
int checkWin(int position);

int main() {
    char board[SIZE][SIZE];
    int positions[NUM_PLAYERS] = {0}; // Players start at position 0
    int currentPlayer = 0;
    srand(time(0)); // Seed for randomness

    // Initialize game board
    initializeBoard(board);

    printf("Welcome to the Table Game!\n");
    printf("Reach the end of the table to win!\n");

    while (1) {
        int roll = rollDice();
        printf("Player %d rolled a %d\n", currentPlayer + 1, roll);
        
        positions[currentPlayer] = movePlayer(positions[currentPlayer], roll);
        displayBoard(board, positions);

        if (checkWin(positions[currentPlayer])) {
            printf("Player %d wins!\n", currentPlayer + 1);
            break;
        }

        // Switch to the next player
        currentPlayer = (currentPlayer + 1) % NUM_PLAYERS;
    }

    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }
    board[SIZE - 1][SIZE - 1] = 'F'; // Finish line
}

void displayBoard(char board[SIZE][SIZE], int positions[NUM_PLAYERS]) {
    // Clear the board and set player markers
    char tempBoard[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            tempBoard[i][j] = board[i][j];
        }
    }

    // Set player positions on the board
    for (int p = 0; p < NUM_PLAYERS; p++) {
        int position = positions[p];
        int x = position / SIZE; // Row
        int y = position % SIZE; // Column
        if (x < SIZE) {
            tempBoard[x][y] = 'P'; // Player marker
        }
    }

    // Display board
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", tempBoard[i][j]);
        }
        printf("\n");
    }
}

int rollDice() {
    return rand() % 6 + 1; // Random number between 1 and 6
}

int movePlayer(int position, int roll) {
    position += roll; // Move player forward
    if (position >= SIZE * SIZE) {
        position = SIZE * SIZE - 1; // Clamp to finish line
    }
    return position;
}

int checkWin(int position) {
    return position == SIZE * SIZE - 1; // Finish line position
}