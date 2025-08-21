//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY_CELL ' '

// Global variables
char board[BOARD_SIZE][BOARD_SIZE];
char current_player;

// Function prototypes
void initialize_board();
void print_board();
int check_winner();
int minimax(int depth, char board[BOARD_SIZE][BOARD_SIZE], char player);
int evaluate_board(char board[BOARD_SIZE][BOARD_SIZE]);
void make_move(int row, int col);
void ai_move();

// Main function
int main() {
    // Initialize the game
    initialize_board();
    current_player = PLAYER_X;

    // Game loop
    while (1) {
        // Print the board
        print_board();

        // Get the player's move
        if (current_player == PLAYER_X) {
            int row, col;
            printf("Player X, enter your move (row, column): ");
            scanf("%d %d", &row, &col);

            // Validate the move
            while (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || board[row][col] != EMPTY_CELL) {
                printf("Invalid move. Try again: ");
                scanf("%d %d", &row, &col);
            }

            // Make the move
            make_move(row, col);
        } else {
            // AI makes its move
            ai_move();
        }

        // Check for a winner
        int winner = check_winner();
        if (winner == PLAYER_X) {
            printf("Player X wins!\n");
            break;
        } else if (winner == PLAYER_O) {
            printf("Player O wins!\n");
            break;
        } else if (winner == 0) {
            // Tie
            printf("Tie!\n");
            break;
        }

        // Switch players
        current_player = (current_player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    return 0;
}

// Initialize the game board
void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY_CELL;
        }
    }
}

// Print the game board
void print_board() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("| %c ", board[i][j]);
        }
        printf("|\n");
    }
    printf("\n");
}

// Check if there is a winner
int check_winner() {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != EMPTY_CELL && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] != EMPTY_CELL && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }

    // Check diagonals
    if (board[0][0] != EMPTY_CELL && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] != EMPTY_CELL && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    // No winner yet
    return 0;
}

// Minimax algorithm
int minimax(int depth, char board[BOARD_SIZE][BOARD_SIZE], char player) {
    // Check for a winner
    int winner = check_winner();
    if (winner == PLAYER_X) {
        return -1;
    } else if (winner == PLAYER_O) {
        return 1;
    } else if (winner == 0) {
        return 0;
    }

    // Recursively evaluate all possible moves
    int best_score = (player == PLAYER_X) ? -1000 : 1000;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Skip if the cell is not empty
            if (board[i][j] != EMPTY_CELL) {
                continue;
            }

            // Make the move
            board[i][j] = player;

            // Recursively evaluate the move
            int score = minimax(depth + 1, board, (player == PLAYER_X) ? PLAYER_O : PLAYER_X);

            // Update the best score
            if ((player == PLAYER_X && score > best_score) || (player == PLAYER_O && score < best_score)) {
                best_score = score;
            }

            // Undo the move
            board[i][j] = EMPTY_CELL;
        }
    }

    return best_score;
}

// Evaluate the game board
int evaluate_board(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Check for a winner
    int winner = check_winner();
    if (winner == PLAYER_X) {
        return -1;
    } else if (winner == PLAYER_O) {
        return 1;
    } else if (winner == 0) {
        return 0;
    }

    // Evaluate the board based on the number of X's and O's
    int x_count = 0;
    int o_count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == PLAYER_X) {
                x_count++;
            } else if (board[i][j] == PLAYER_O) {
                o_count++;
            }
        }
    }

    return x_count - o_count;
}

// Make a move on the game board
void make_move(int row, int col) {
    board[row][col] = current_player;
}

// AI move
void ai_move() {
    int best_score = -1000;
    int best_move_row = -1;
    int best_move_col = -1;

    // Loop through all possible moves
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Skip if the cell is not empty
            if (board[i][j] != EMPTY_CELL) {
                continue;
            }

            // Make the move
            board[i][j] = PLAYER_O;

            // Evaluate the move
            int score = minimax(0, board, PLAYER_X);

            // Update the best score
            if (score > best_score) {
                best_score = score;
                best_move_row = i;
                best_move_col = j;
            }

            // Undo the move
            board[i][j] = EMPTY_CELL;
        }
    }

    // Make the best move
    make_move(best_move_row, best_move_col);
}