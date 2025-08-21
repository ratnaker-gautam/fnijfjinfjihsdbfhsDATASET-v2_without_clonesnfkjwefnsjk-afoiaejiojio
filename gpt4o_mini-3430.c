//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4
#define TOTAL_PAIRS (SIZE * SIZE) / 2

void initializeBoard(int board[SIZE][SIZE]) {
    int numbers[TOTAL_PAIRS * 2];
    for (int i = 0; i < TOTAL_PAIRS; i++) {
        numbers[i] = i + 1;
        numbers[i + TOTAL_PAIRS] = i + 1;
    }

    // Shuffle the numbers
    for (int i = 0; i < TOTAL_PAIRS * 2; i++) {
        int j = rand() % (TOTAL_PAIRS * 2);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Fill the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = numbers[i * SIZE + j];
        }
    }
}

void displayBoard(int board[SIZE][SIZE], int revealed[SIZE][SIZE]) {
    printf("Memory Game Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (revealed[i][j]) {
                printf("%2d ", board[i][j]);
            } else {
                printf(" * ");
            }
        }
        printf("\n");
    }
}

int isWinner(int score1, int score2) {
    if (score1 > score2) {
        printf("Player 1 wins!\n");
        return 1;
    } else if (score2 > score1) {
        printf("Player 2 wins!\n");
        return 1;
    } else {
        printf("It's a tie!\n");
        return 1;
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    int revealed[SIZE][SIZE] = {0};
    int score1 = 0, score2 = 0;
    int player = 1;

    initializeBoard(board);

    int turns = 0;
    while (turns < (TOTAL_PAIRS)) {
        displayBoard(board, revealed);
        printf("Player %d's turn:\n", player);

        int x1, y1, x2, y2;
        printf("Choose the first card (row and column): ");
        scanf("%d %d", &x1, &y1);
        x1--; y1--; // Adjust for 0-based index

        if (revealed[x1][y1]) {
            printf("Card already revealed, try again!\n");
            continue;
        }

        revealed[x1][y1] = 1;
        displayBoard(board, revealed);

        printf("Choose the second card (row and column): ");
        scanf("%d %d", &x2, &y2);
        x2--; y2--; // Adjust for 0-based index

        if (revealed[x2][y2] || (x1 == x2 && y1 == y2)) {
            printf("Card already revealed or same card, try again!\n");
            revealed[x1][y1] = 0; // Hide the first card again
            continue;
        }

        revealed[x2][y2] = 1;
        displayBoard(board, revealed);

        if (board[x1][y1] == board[x2][y2]) {
            printf("Match found!\n");
            if (player == 1) {
                score1++;
            } else {
                score2++;
            }
            turns++;
        } else {
            printf("No match. Hiding cards again.\n");
            revealed[x1][y1] = 0;
            revealed[x2][y2] = 0;
            player = (player == 1) ? 2 : 1; // Switch players
        }

        // Swap players after every turn
        if (turns % 2 == 0) {
            player = (player == 1) ? 2 : 1;
        }
    }

    displayBoard(board, revealed);
    printf("Game Over!\nFinal Scores: Player 1: %d, Player 2: %d\n", score1, score2);
    isWinner(score1, score2);

    return 0;
}