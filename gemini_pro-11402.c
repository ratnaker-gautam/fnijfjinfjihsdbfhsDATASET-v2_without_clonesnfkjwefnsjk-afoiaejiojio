//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3
#define COMPUTER 'O'
#define HUMAN 'X'
#define EMPTY ' '

char board[BOARD_SIZE][BOARD_SIZE];

int check_win(char player) {
    int i, j;

    // Check rows
    for (i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }

    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return 1;
    }

    return 0;
}

int minimax(int depth, char player) {
    int i, j;
    int best_score = -1000;
    int current_score;

    // Check if the game is over
    if (check_win(COMPUTER)) {
        return 10;
    } else if (check_win(HUMAN)) {
        return -10;
    } else if (is_board_full()) {
        return 0;
    }

    // Try all possible moves
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                // Make the move
                board[i][j] = player;

                // Recursively call minimax to evaluate the move
                current_score = minimax(depth + 1, player == COMPUTER ? HUMAN : COMPUTER);

                // Undo the move
                board[i][j] = EMPTY;

                // Update the best score
                if (current_score > best_score) {
                    best_score = current_score;
                }
            }
        }
    }

    return best_score;
}

int find_best_move(char player) {
    int i, j;
    int best_score = -1000;
    int best_i = -1;
    int best_j = -1;

    // Try all possible moves
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                // Make the move
                board[i][j] = player;

                // Recursively call minimax to evaluate the move
                int current_score = minimax(0, player == COMPUTER ? HUMAN : COMPUTER);

                // Undo the move
                board[i][j] = EMPTY;

                // Update the best score
                if (current_score > best_score) {
                    best_score = current_score;
                    best_i = i;
                    best_j = j;
                }
            }
        }
    }

    return best_i * BOARD_SIZE + best_j;
}

int is_board_full() {
    int i, j;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }

    return 1;
}

void print_board() {
    int i, j;

    printf("  0 1 2\n");
    printf("0 ");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%c ", board[0][i]);
    }
    printf("\n1 ");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%c ", board[1][i]);
    }
    printf("\n2 ");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%c ", board[2][i]);
    }
    printf("\n");
}

int main() {
    int i, j;

    // Initialize the board
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    // Print the board
    print_board();

    // Get the player's move
    printf("Enter your move (row, column): ");
    scanf("%d %d", &i, &j);

    // Make the player's move
    board[i][j] = HUMAN;

    // Print the board
    print_board();

    // Get the computer's move
    int move = find_best_move(COMPUTER);
    i = move / BOARD_SIZE;
    j = move % BOARD_SIZE;

    // Make the computer's move
    board[i][j] = COMPUTER;

    // Print the board
    print_board();

    // Check if the game is over
    if (check_win(COMPUTER)) {
        printf("Computer wins!\n");
    } else if (check_win(HUMAN)) {
        printf("You win!\n");
    } else if (is_board_full()) {
        printf("Tie game!\n");
    }

    return 0;
}