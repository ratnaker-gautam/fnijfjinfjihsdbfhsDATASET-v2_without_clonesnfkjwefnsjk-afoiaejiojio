//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

// Represents a single square on the game board.
typedef enum {
    EMPTY,
    X,
    O
} Square;

// Represents the entire game board.
typedef Square Board[BOARD_SIZE][BOARD_SIZE];

// Prints the current state of the game board.
void print_board(const Board board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case X:
                    printf("X");
                    break;
                case O:
                    printf("O");
                    break;
            }
            if (j < BOARD_SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (i < BOARD_SIZE - 1) {
            printf("---+---+---\n");
        }
    }
}

// Checks if a given square is empty.
int is_empty(const Square square) {
    return square == EMPTY;
}

// Checks if the game board is full.
int is_board_full(const Board board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (is_empty(board[i][j])) {
                return 0;
            }
        }
    }
    return 1;
}

// Checks if a given player has won the game.
int has_won(const Board board, const Square player) {
    // Check rows.
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
    }

    // Check columns.
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
            return 1;
        }
    }

    // Check diagonals.
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return 1;
    }

    return 0;
}

// Makes a move on the game board.
void make_move(Board board, const int row, const int col, const Square player) {
    board[row][col] = player;
}

// Gets the best move for the AI player.
int get_best_move(const Board board, const Square player) {
    // If the AI player can win in one move, make that move.
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (is_empty(board[i][j])) {
                make_move(board, i, j, player);
                if (has_won(board, player)) {
                    return i * BOARD_SIZE + j;
                }
                make_move(board, i, j, EMPTY);
            }
        }
    }

    // If the human player can win in one move, block that move.
    Square opponent = player == X ? O : X;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (is_empty(board[i][j])) {
                make_move(board, i, j, opponent);
                if (has_won(board, opponent)) {
                    return i * BOARD_SIZE + j;
                }
                make_move(board, i, j, EMPTY);
            }
        }
    }

    // Otherwise, make a move that gives the AI player the best chance of winning.
    int best_score = -1000;
    int best_move = -1;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (is_empty(board[i][j])) {
                make_move(board, i, j, player);
                int score = minimax(board, player, opponent, 0);
                make_move(board, i, j, EMPTY);
                if (score > best_score) {
                    best_score = score;
                    best_move = i * BOARD_SIZE + j;
                }
            }
        }
    }

    return best_move;
}

// Uses the minimax algorithm to evaluate the board and return a score.
int minimax(const Board board, const Square player, const Square opponent, const int depth) {
    // If the AI player has won, return a high score.
    if (has_won(board, player)) {
        return 100 - depth;
    }

    // If the human player has won, return a low score.
    if (has_won(board, opponent)) {
        return -100 + depth;
    }

    // If the board is full, return a tie score.
    if (is_board_full(board)) {
        return 0;
    }

    // Get the best move for the AI player.
    int best_score = -1000;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (is_empty(board[i][j])) {
                make_move(board, i, j, player);
                int score = minimax(board, player, opponent, depth + 1);
                make_move(board, i, j, EMPTY);
                if (score > best_score) {
                    best_score = score;
                }
            }
        }
    }

    return best_score;
}

int main() {
    Board board;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    int turn = 0;  // 0 for human player, 1 for AI player

    while (!has_won(board, X) && !has_won(board, O) && !is_board_full(board)) {
        if (turn == 0) {
            // Get the human player's move.
            int row, col;
            printf("Enter your move (row, col): ");
            scanf("%d %d", &row, &col);

            // Validate the human player's move.
            while (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || !is_empty(board[row][col])) {
                printf("Invalid move. Enter your move again: ");
                scanf("%d %d", &row, &col);
            }

            // Make the human player's move.
            make_move(board, row, col, X);

            turn = 1;
        } else {
            // Get the AI player's move.
            int move = get_best_move(board, O);
            int row = move / BOARD_SIZE;
            int col = move % BOARD_SIZE;

            // Make the AI player's move.
            make_move(board, row, col, O);

            turn = 0;
        }

        print_board(board);
    }

    if (has_won(board, X)) {
        printf("Congratulations! You won.\n");
    } else if (has_won(board, O)) {
        printf("Sorry, but the AI has defeated you.\n");
    } else {
        printf("Game ended in a tie.\n");
    }

    return 0;
}