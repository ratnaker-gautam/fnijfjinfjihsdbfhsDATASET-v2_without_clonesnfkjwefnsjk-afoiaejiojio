//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 6
#define NUM_COLS 7
#define NUM_PLAYERS 2
#define RED 1
#define YELLOW 2

// Initializes the game board
void init_board(int board[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            board[i][j] = 0;
        }
    }
}

// Prints the game board
void print_board(int board[NUM_ROWS][NUM_COLS]) {
    for (int i = NUM_ROWS - 1; i >= 0; i--) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (board[i][j] == RED) {
                printf("R ");
            } else if (board[i][j] == YELLOW) {
                printf("Y ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
    printf("-----------------\n");
    printf(" 1 2 3 4 5 6 7\n");
}

// Gets a valid move from the player
int get_move(int board[NUM_ROWS][NUM_COLS], int player) {
    int move;
    while (1) {
        printf("Player %d, choose a move (1-7): ", player);
        scanf("%d", &move);
        if (move < 1 || move > NUM_COLS || board[NUM_ROWS - 1][move - 1] != 0) {
            printf("Invalid move. Please try again.\n");
        } else {
            break;
        }
    }
    return move - 1;
}

// Drops a piece into the board
void drop_piece(int board[NUM_ROWS][NUM_COLS], int player, int move) {
    for (int i = NUM_ROWS - 1; i >= 0; i--) {
        if (board[i][move] == 0) {
            board[i][move] = player;
            break;
        }
    }
}

// Checks if there is a winner
int check_winner(int board[NUM_ROWS][NUM_COLS]) {
    // Check for horizontal wins
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS - 3; j++) {
            if (board[i][j] != 0 && board[i][j] == board[i][j + 1] && board[i][j] == board[i][j + 2] && board[i][j] == board[i][j + 3]) {
                return board[i][j];
            }
        }
    }

    // Check for vertical wins
    for (int j = 0; j < NUM_COLS; j++) {
        for (int i = 0; i < NUM_ROWS - 3; i++) {
            if (board[i][j] != 0 && board[i][j] == board[i + 1][j] && board[i][j] == board[i + 2][j] && board[i][j] == board[i + 3][j]) {
                return board[i][j];
            }
        }
    }

    // Check for diagonal wins
    for (int i = 0; i < NUM_ROWS - 3; i++) {
        for (int j = 0; j < NUM_COLS - 3; j++) {
            if (board[i][j] != 0 && board[i][j] == board[i + 1][j + 1] && board[i][j] == board[i + 2][j + 2] && board[i][j] == board[i + 3][j + 3]) {
                return board[i][j];
            }
            if (board[i][NUM_COLS - 1 - j] != 0 && board[i][NUM_COLS - 1 - j] == board[i + 1][NUM_COLS - 2 - j] && board[i][NUM_COLS - 1 - j] == board[i + 2][NUM_COLS - 3 - j] && board[i][NUM_COLS - 1 - j] == board[i + 3][NUM_COLS - 4 - j]) {
                return board[i][NUM_COLS - 1 - j];
            }
        }
    }

    return 0;
}

// Main game loop
int main() {
    srand(time(NULL));

    int board[NUM_ROWS][NUM_COLS];
    int current_player = RED;
    int winner = 0;

    init_board(board);

    while (winner == 0) {
        print_board(board);

        int move = get_move(board, current_player);

        drop_piece(board, current_player, move);

        winner = check_winner(board);

        current_player = (current_player == RED) ? YELLOW : RED;
    }

    print_board(board);

    if (winner == RED) {
        printf("Player 1 (RED) wins!\n");
    } else if (winner == YELLOW) {
        printf("Player 2 (YELLOW) wins!\n");
    }

    return 0;
}