//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#define SIZE 100

int main() {
    // Initialize the board
    char board[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '*';
        }
    }

    // Place the pairs of letters on the board
    int pairs = 10;
    int letters[pairs * 2];
    for (int i = 0; i < pairs; i++) {
        letters[i * 2] = letters[i * 2 + 1] = 'A' + i;
    }
    for (int i = 0; i < pairs * 2; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        while (board[x][y] != '*') {
            x = rand() % SIZE;
            y = rand() % SIZE;
        }
        board[x][y] = letters[i];
    }

    // Print the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    // Get the player's input
    int x1, y1, x2, y2;
    while (1) {
        printf("Enter the coordinates of the first card (x1, y1): ");
        scanf("%d %d", &x1, &y1);
        printf("Enter the coordinates of the second card (x2, y2): ");
        scanf("%d %d", &x2, &y2);

        // Check if the cards match
        if (board[x1][y1] == board[x2][y2]) {
            printf("Cards match!\n");
            board[x1][y1] = board[x2][y2] = ' ';
        } else {
            printf("Cards do not match!\n");
        }

        // Check if the game is over
        int pairs_left = 0;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] != '*') {
                    pairs_left++;
                }
            }
        }
        if (pairs_left == 0) {
            printf("Game over! You win!\n");
            break;
        }
    }

    return 0;
}