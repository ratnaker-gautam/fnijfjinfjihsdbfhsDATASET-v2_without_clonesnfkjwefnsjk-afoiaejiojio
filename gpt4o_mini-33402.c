//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 4 // 4x4 grid
#define PAIRS (SIZE * SIZE / 2)

void initializeBoard(char board[SIZE][SIZE], char values[PAIRS]) {
    int index = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '*'; // Set the board to hidden state
        }
    }

    // Fill the board with pairs
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (index < PAIRS) {
                board[i][j] = values[index];
                index++;
            } else {
                index = 0;
            }
        }
    }

    // Shuffle values on the board
    for (int i = 0; i < SIZE * SIZE; i++) {
        int j = rand() % (SIZE * SIZE);
        char temp = values[i % PAIRS];
        values[i % PAIRS] = values[j % PAIRS];
        values[j % PAIRS] = temp;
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
}

bool checkMatch(char board[SIZE][SIZE], int x1, int y1, int x2, int y2) {
    return board[x1][y1] == board[x2][y2];
}

int main() {
    srand(time(NULL));
    
    char values[PAIRS] = {'A', 'A', 'B', 'B', 'C', 'C', 'D', 'D'};
    char board[SIZE][SIZE];
    int attempts = 0;
    int pairsFound = 0;
    int x1, y1, x2, y2;

    initializeBoard(board, values);
    
    while (pairsFound < PAIRS) {
        printBoard(board);
        
        printf("Choose first card (row and column): ");
        scanf("%d %d", &x1, &y1);
        printf("You chose %c at (%d, %d)\n", board[x1][y1], x1, y1);
        board[x1][y1] = board[x1][y1]; // reveal first card

        printBoard(board);
        
        printf("Choose second card (row and column): ");
        scanf("%d %d", &x2, &y2);
        printf("You chose %c at (%d, %d)\n", board[x2][y2], x2, y2);
        board[x2][y2] = board[x2][y2]; // reveal second card

        // Check for match
        attempts++;
        if (checkMatch(board, x1, y1, x2, y2)) {
            printf("It's a match!\n");
            pairsFound++;
        } else {
            printf("Not a match. Try again.\n");
            board[x1][y1] = '*'; // hide the first card again
            board[x2][y2] = '*'; // hide the second card again
        }
    }

    printBoard(board);
    printf("Congratulations! You've found all pairs in %d attempts!\n", attempts);
    
    return 0;
}