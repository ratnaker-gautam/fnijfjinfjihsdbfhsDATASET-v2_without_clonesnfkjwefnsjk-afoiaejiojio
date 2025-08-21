//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

char board[SIZE][SIZE];

void print_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int check_winner() {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // Check columns
    for (int i = 0; i < SIZE; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[2][0] == board[1][1] && board[1][1] == board[0][2]) {
        return board[2][0];
    }

    return 0;
}

int main() {
    // Initialize the board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }

    // Print the initial board
    print_board();

    // Get player input
    while (1) {
        printf("Enter a row and column (e.g. 1 2): ");
        int row, col;
        scanf("%d %d", &row, &col);

        // Validate input
        if (row < 1 || row > SIZE || col < 1 || col > SIZE) {
            printf("Invalid input. Please enter a row and column between 1 and %d.\n", SIZE);
            continue;
        }

        // Check if the space is already occupied
        if (board[row - 1][col - 1] != ' ') {
            printf("Space is already occupied. Please choose another one.\n");
            continue;
        }

        // Place player's symbol
        board[row - 1][col - 1] = 'X';

        // Print the updated board
        print_board();

        // Check for a winner
        int winner = check_winner();
        if (winner != 0) {
            printf("Player %c wins!\n", winner);
            break;
        }

        // Get computer input
        int computer_row, computer_col;
        do {
            computer_row = rand() % SIZE;
            computer_col = rand() % SIZE;
        } while (board[computer_row][computer_col] != ' ');

        // Place computer's symbol
        board[computer_row][computer_col] = 'O';

        // Print the updated board
        print_board();

        // Check for a winner
        winner = check_winner();
        if (winner != 0) {
            printf("Computer wins!\n");
            break;
        }
    }

    return 0;
}