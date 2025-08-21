//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 4
#define TOTAL_PAIRS (SIZE * SIZE) / 2

void initializeBoard(char board[SIZE][SIZE], char symbols[TOTAL_PAIRS * 2]) {
    int index = 0;
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        board[index / SIZE][index % SIZE] = symbols[i];
        index++;
        board[index / SIZE][index % SIZE] = symbols[i];
        index++;
    }

    // Shuffle the board
    for (int i = 0; i < SIZE * SIZE; i++) {
        int j = rand() % (SIZE * SIZE);
        char temp = board[i / SIZE][i % SIZE];
        board[i / SIZE][i % SIZE] = board[j / SIZE][j % SIZE];
        board[j / SIZE][j % SIZE] = temp;
    }
}

void displayBoard(char board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    printf("Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j])
                printf(" %c ", board[i][j]);
            else
                printf(" * ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char board[SIZE][SIZE];
    int revealed[SIZE][SIZE] = {0}; // Track revealed cards
    char symbols[TOTAL_PAIRS * 2] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    
    // Initialize the game board
    initializeBoard(board, symbols);
    
    int pairsFound = 0;
    
    while (pairsFound < TOTAL_PAIRS) {
        displayBoard(board, revealed);
        
        int r1, c1, r2, c2;
        printf("Select first card (row and column): ");
        scanf("%d %d", &r1, &c1);
        r1--; c1--; // Convert to zero-based index
        
        if (revealed[r1][c1]) {
            printf("Card already revealed! Choose again.\n");
            continue;
        }

        revealed[r1][c1] = 1;
        displayBoard(board, revealed);
        
        printf("Select second card (row and column): ");
        scanf("%d %d", &r2, &c2);
        r2--; c2--; // Convert to zero-based index

        if (revealed[r2][c2]) {
            printf("Card already revealed! Choose again.\n");
            revealed[r1][c1] = 0; // Hide the first card again
            continue;
        }

        revealed[r2][c2] = 1;
        displayBoard(board, revealed);

        if (board[r1][c1] == board[r2][c2]) {
            printf("It's a match!\n");
            pairsFound++;
        } else {
            printf("Not a match! Try again.\n");
            revealed[r1][c1] = 0;
            revealed[r2][c2] = 0;
        }
    }

    printf("Congratulations! You found all pairs!\n");
    return 0;
}