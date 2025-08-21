//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4 // Grid size (4x4)
#define MAX_PAIRS (SIZE * SIZE) / 2

void initializeBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    int numbers[MAX_PAIRS];
    for (int i = 0; i < MAX_PAIRS; i++) {
        numbers[i] = i + 1;  // Fill numbers 1 to MAX_PAIRS
    }

    // Shuffle numbers and populate board
    for (int i = 0; i < MAX_PAIRS; i++) {
        board[i / (SIZE / 2)][(i % (SIZE / 2)) * 2] = numbers[i];
        board[i / (SIZE / 2)][(i % (SIZE / 2)) * 2 + 1] = numbers[i];
    }

    // Shuffle board positions
    for (int i = 0; i < 100; i++) {
        int r1 = rand() % SIZE;
        int r2 = rand() % SIZE;
        int c1 = rand() % SIZE;
        int c2 = rand() % SIZE;
        int temp = board[r1][c1];
        board[r1][c1] = board[r2][c2];
        board[r2][c2] = temp;
    }

    // Initialize revealed board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            revealed[i][j] = 0; // 0 means hidden
        }
    }
}

void displayBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    printf("   0 1 2 3\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf("%d ", board[i][j]);
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

int main() {
    int board[SIZE][SIZE];
    int revealed[SIZE][SIZE];
    int pairCount = 0;
    int attempts = 0;

    srand(time(NULL));
    initializeBoard(board, revealed);
    
    while (pairCount < MAX_PAIRS) {
        displayBoard(board, revealed);
        printf("Choose two positions to reveal (row col):\n");

        int row1, col1, row2, col2;
        printf("First choice (row col): ");
        scanf("%d %d", &row1, &col1);
        printf("Second choice (row col): ");
        scanf("%d %d", &row2, &col2);

        if (row1 < 0 || row1 >= SIZE || col1 < 0 || col1 >= SIZE || 
            row2 < 0 || row2 >= SIZE || col2 < 0 || col2 >= SIZE ||
            (row1 == row2 && col1 == col2) || revealed[row1][col1] || revealed[row2][col2]) {
            printf("Invalid selection, please try again.\n");
            continue;
        }

        revealed[row1][col1] = 1;
        revealed[row2][col2] = 1;
        attempts++;

        displayBoard(board, revealed);

        if (board[row1][col1] == board[row2][col2]) {
            printf("It's a match!\n");
            pairCount++;
        } else {
            printf("Not a match, try again.\n");
            revealed[row1][col1] = 0; // Hide again
            revealed[row2][col2] = 0; // Hide again
        }
    }

    printf("Congratulations! You've matched all pairs in %d attempts!\n", attempts);
    return 0;
}