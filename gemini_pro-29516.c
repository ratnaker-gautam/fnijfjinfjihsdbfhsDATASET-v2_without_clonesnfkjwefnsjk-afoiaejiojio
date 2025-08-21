//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 6
#define NUM_COLS 7

char board[NUM_ROWS][NUM_COLS];

void print_board() {
    int i, j;
    printf("  ");
    for (i = 0; i < NUM_COLS; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");
    for (i = 0; i < NUM_ROWS; i++) {
        printf("%d ", i + 1);
        for (j = 0; j < NUM_COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_winner(int row, int col) {
    int i, j, count;
    // Check horizontal
    count = 1;
    for (i = col + 1; i < NUM_COLS && board[row][i] == board[row][col]; i++) {
        count++;
    }
    for (i = col - 1; i >= 0 && board[row][i] == board[row][col]; i--) {
        count++;
    }
    if (count >= 4) {
        return 1;
    }

    // Check vertical
    count = 1;
    for (i = row + 1; i < NUM_ROWS && board[i][col] == board[row][col]; i++) {
        count++;
    }
    for (i = row - 1; i >= 0 && board[i][col] == board[row][col]; i--) {
        count++;
    }
    if (count >= 4) {
        return 1;
    }

    // Check diagonal (/)
    count = 1;
    for (i = row + 1, j = col + 1; i < NUM_ROWS && j < NUM_COLS && board[i][j] == board[row][col]; i++, j++) {
        count++;
    }
    for (i = row - 1, j = col - 1; i >= 0 && j >= 0 && board[i][j] == board[row][col]; i--, j--) {
        count++;
    }
    if (count >= 4) {
        return 1;
    }

    // Check diagonal (\)
    count = 1;
    for (i = row + 1, j = col - 1; i < NUM_ROWS && j >= 0 && board[i][j] == board[row][col]; i++, j--) {
        count++;
    }
    for (i = row - 1, j = col + 1; i >= 0 && j < NUM_COLS && board[i][j] == board[row][col]; i--, j++) {
        count++;
    }
    if (count >= 4) {
        return 1;
    }

    return 0;
}

int main() {
    int i, j, player, row, col;
    char symbol;

    // Initialize the board
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            board[i][j] = ' ';
        }
    }

    // Seed the random number generator
    srand(time(NULL));

    // Start the game loop
    while (1) {
        // Get the player's move
        printf("Player %d's turn (1-7): ", player + 1);
        scanf("%d", &col);
        col--;

        // Check if the column is full
        if (board[0][col] != ' ') {
            printf("Column %d is full. Please choose another column.\n", col + 1);
            continue;
        }

        // Drop the player's symbol into the column
        for (i = NUM_ROWS - 1; i >= 0; i--) {
            if (board[i][col] == ' ') {
                board[i][col] = player + 'A';
                break;
            }
        }

        // Print the board
        print_board();

        // Check for a winner
        if (check_winner(i, col)) {
            printf("Player %d wins!\n", player + 1);
            break;
        }

        // Switch players
        player = (player + 1) % 2;
    }

    return 0;
}