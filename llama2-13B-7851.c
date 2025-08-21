//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

// Structure to represent the game board
typedef struct {
    char grid[MAX_WIDTH][MAX_HEIGHT];
    int score;
} game_board_t;

// Function to print the game board
void print_board(game_board_t *board) {
    int i, j;

    printf("  1 | 2 | 3 \n");
    printf("  ---------\n");
    printf("  4 | 5 | 6 \n");
    printf("  ---------\n");
    printf("  7 | 8 | 9 \n");
    printf("  ---------\n");

    for (i = 0; i < MAX_WIDTH; i++) {
        for (j = 0; j < MAX_HEIGHT; j++) {
            if (board->grid[i][j] == 'X') {
                printf("X");
            } else if (board->grid[i][j] == 'O') {
                printf("O");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to make a move
void make_move(game_board_t *board, int row, int col) {
    if (row < 0 || row >= MAX_WIDTH || col < 0 || col >= MAX_HEIGHT) {
        printf("Invalid move! Please try again.\n");
        return;
    }

    if (board->grid[row][col] == 'X') {
        printf("You have placed your 'X' in the same spot as your previous move. Do you want to change your mind? (y/n): ");
        char response;
        scanf(" %c", &response);
        if (response == 'n') {
            board->grid[row][col] = 'X';
        } else {
            board->grid[row][col] = 'O';
        }
    } else {
        board->grid[row][col] = 'X';
    }
}

// Function to determine the winner
int determine_winner(game_board_t *board) {
    int rows[MAX_WIDTH];
    int cols[MAX_HEIGHT];
    int i, j;

    // Initialize rows and cols with -1 to indicate empty spaces
    for (i = 0; i < MAX_WIDTH; i++) {
        rows[i] = -1;
    }
    for (j = 0; j < MAX_HEIGHT; j++) {
        cols[j] = -1;
    }

    // Loop through the game board and check for wins
    for (i = 0; i < MAX_WIDTH; i++) {
        for (j = 0; j < MAX_HEIGHT; j++) {
            if (board->grid[i][j] == 'X') {
                // Check rows
                for (int k = 0; k < MAX_WIDTH; k++) {
                    if (rows[k] == -1 || board->grid[k][j] == 'O') {
                        continue;
                    }
                    rows[k] = i;
                    break;
                }

                // Check cols
                for (int k = 0; k < MAX_HEIGHT; k++) {
                    if (cols[k] == -1 || board->grid[i][k] == 'O') {
                        continue;
                    }
                    cols[k] = j;
                    break;
                }

                // If a win is found, return the winner
                if (rows[0] != -1 && cols[0] != -1) {
                    return (rows[0] == i && cols[0] == j) ? 'X' : 'O';
                }
            }
        }
    }

    // If no win is found, return 'NONE'
    return 'NONE';
}

int main() {
    game_board_t board;

    // Initialize the game board with random 'X' and 'O' values
    for (int i = 0; i < MAX_WIDTH; i++) {
        for (int j = 0; j < MAX_HEIGHT; j++) {
            board.grid[i][j] = 'X';
        }
    }

    printf("Welcome to Tic-Tac-Toe!\n");

    while (1) {
        // Print the game board
        print_board(&board);

        // Ask the player for their move
        printf("Enter a row (1-8) and column (1-9): ");
        int row, col;
        scanf("%d%d", &row, &col);

        // Make the move
        make_move(&board, row, col);

        // Determine the winner
        char winner = determine_winner(&board);

        // Print the winner
        if (winner != 'NONE') {
            printf("Congratulations, you won! The winner is %c.\n", winner);
        } else {
            printf("It's a tie! No one won.\n");
        }
    }

    return 0;
}