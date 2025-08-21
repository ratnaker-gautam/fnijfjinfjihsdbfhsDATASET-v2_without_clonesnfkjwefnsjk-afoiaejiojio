//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define GRID_SIZE 4
#define PAIRS (GRID_SIZE * GRID_SIZE) / 2

const char symbols[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

void initializeBoard(char board[GRID_SIZE][GRID_SIZE]) {
    bool used[PAIRS] = { false };
    int pairCount = 0;

    for (int i = 0; i < GRID_SIZE; ++i) {
        for (int j = 0; j < GRID_SIZE; ++j) {
            while (true) {
                int index = rand() % PAIRS; // Pick a random pair index
                if (!used[index]) {
                    used[index] = true;
                    board[i][j] = symbols[index];
                    break;
                }
            }
        }
    }
}

void displayBoard(char board[GRID_SIZE][GRID_SIZE], bool revealed[GRID_SIZE][GRID_SIZE]) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (revealed[i][j]) {
                printf("%c ", board[i][j]);
            } else {
                printf("* "); // Hidden state
            }
        }
        printf("\n");
    }
}

bool checkMatch(char board[GRID_SIZE][GRID_SIZE], int x1, int y1, int x2, int y2) {
    return board[x1][y1] == board[x2][y2];
}

int main() {
    srand(time(NULL));
    char board[GRID_SIZE][GRID_SIZE];
    bool revealed[GRID_SIZE][GRID_SIZE] = { false };
    int turns = 0;
    int matchesFound = 0;

    initializeBoard(board);

    printf("Welcome to the Memory Game!\n");
    printf("You need to find all pairs in the grid. \n");
    displayBoard(board, revealed);

    while (matchesFound < PAIRS) {
        int x1, y1, x2, y2;

        printf("Enter the coordinates of the first card (row and column): ");
        scanf("%d %d", &x1, &y1);
        x1--; y1--; // Adjusting to 0-based index

        if (x1 < 0 || x1 >= GRID_SIZE || y1 < 0 || y1 >= GRID_SIZE || revealed[x1][y1]) {
            printf("Invalid selection. Try again.\n");
            continue;
        }

        revealed[x1][y1] = true;
        displayBoard(board, revealed);

        printf("Enter the coordinates of the second card (row and column): ");
        scanf("%d %d", &x2, &y2);
        x2--; y2--; // Adjusting to 0-based index

        if (x2 < 0 || x2 >= GRID_SIZE || y2 < 0 || y2 >= GRID_SIZE || revealed[x2][y2] || (x1 == x2 && y1 == y2)) {
            revealed[x1][y1] = false; // Hide the first card again
            printf("Invalid selection. Try again.\n");
            continue;
        }

        revealed[x2][y2] = true;
        displayBoard(board, revealed);

        turns++;

        if (checkMatch(board, x1, y1, x2, y2)) {
            printf("It's a match! You found one pair.\n");
            matchesFound++;
        } else {
            printf("Not a match. Try again!\n");
            revealed[x1][y1] = false; // Hide the cards again
            revealed[x2][y2] = false; // Hide the cards again
        }
        
        // Prompt to view the board again during the turns
        printf("Current score: %d turns, Pairs found: %d \n", turns, matchesFound);
        displayBoard(board, revealed);
    }

    printf("Congratulations! You've found all pairs in %d turns!\n", turns);
    return 0;
}