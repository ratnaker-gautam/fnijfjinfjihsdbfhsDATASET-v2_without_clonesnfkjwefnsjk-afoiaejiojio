//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4  // Defining a 4x4 grid

// Function prototypes
void initializeBoard(char board[SIZE][SIZE], char symbols[SIZE * SIZE]);
void displayBoard(char board[SIZE][SIZE], bool revealed[SIZE][SIZE]);
bool allMatched(bool revealed[SIZE][SIZE]);
bool flipCard(char board[SIZE][SIZE], bool revealed[SIZE][SIZE], int x, int y);
void playGame(char board[SIZE][SIZE], char symbols[SIZE * SIZE]);

int main() {
    char board[SIZE][SIZE];
    char symbols[SIZE * SIZE] = {'A', 'A', 'B', 'B', 'C', 'C', 'D', 'D', 'E', 'E', 'F', 'F', 'G', 'G', 'H', 'H'};
    
    srand(time(NULL));  // Seed for random number generation
    initializeBoard(board, symbols);
    playGame(board, symbols);
    
    return 0;
}

void initializeBoard(char board[SIZE][SIZE], char symbols[SIZE * SIZE]) {
    // Shuffle the symbols randomly for the game
    for (int i = SIZE * SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = symbols[i];
        symbols[i] = symbols[j];
        symbols[j] = temp;
    }

    // Fill the board with shuffled symbols
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '*';  // Initialize with hidden symbol
        }
    }
}

void displayBoard(char board[SIZE][SIZE], bool revealed[SIZE][SIZE]) {
    printf("Current Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf(" %c ", board[i][j]);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

bool allMatched(bool revealed[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (!revealed[i][j]) {
                return false;  // Found at least one card that is not matched
            }
        }
    }
    return true;  // All cards are matched
}

bool flipCard(char board[SIZE][SIZE], bool revealed[SIZE][SIZE], int x, int y) {
    if (revealed[x][y]) {
        printf("Card already revealed. Try again!\n");
        return false;
    } else {
        revealed[x][y] = true;
        displayBoard(board, revealed);
        return true;
    }
}

void playGame(char board[SIZE][SIZE], char symbols[SIZE * SIZE]) {
    bool revealed[SIZE][SIZE] = {false};  // Keeps track of revealed cards
    int x1, y1, x2, y2;

    // Place symbols onto the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = symbols[i * SIZE + j];
        }
    }

    while (!allMatched(revealed)) {
        printf("\nSelect the first card (row and column): ");
        scanf("%d %d", &x1, &y1);
        if (!flipCard(board, revealed, x1, y1)) continue;

        printf("Select the second card (row and column): ");
        scanf("%d %d", &x2, &y2);
        if (!flipCard(board, revealed, x2, y2) || (x1 == x2 && y1 == y2)) {
            revealed[x1][y1] = false;  // Hide the first card again if second flip is invalid
            printf("Invalid second selection. The first card will be hidden again.\n");
            continue;
        }

        // Check for a match
        if (board[x1][y1] == board[x2][y2]) {
            printf("Match found!\n");
        } else {
            printf("No match! Hiding cards again.\n");
            revealed[x1][y1] = false;
            revealed[x2][y2] = false;
        }
        displayBoard(board, revealed);
    }

    printf("Congratulations! You've matched all the cards!\n");
}