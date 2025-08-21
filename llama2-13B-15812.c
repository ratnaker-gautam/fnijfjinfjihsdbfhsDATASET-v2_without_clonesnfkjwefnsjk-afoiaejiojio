//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: calm
#include <stdio.h>
#include <stdlib.h>

// Function to print the game board
void print_board(int board[][10]) {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to apply the game of life rules
void apply_rules(int board[][10]) {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            // Count the number of alive neighbors
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 || l == 0) {
                        continue;
                    }
                    if (board[i + k][j + l] != 0) {
                        alive_neighbors++;
                    }
                }
            }

            // Update the cell's state based on the number of alive neighbors
            if (board[i][j] == 0 && alive_neighbors >= 2) {
                board[i][j] = 1;
            } else if (board[i][j] == 1 && alive_neighbors < 2) {
                board[i][j] = 0;
            }
        }
    }
}

// Main function
int main() {
    int board[10][10] = {
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 0, 1, 1, 1, 1, 1, 1}
    };

    printf("Initial board:\n");
    print_board(board);

    for (int i = 0; i < 100; i++) {
        apply_rules(board);
        print_board(board);
        printf("Generation %d\n", i + 1);
    }

    return 0;
}