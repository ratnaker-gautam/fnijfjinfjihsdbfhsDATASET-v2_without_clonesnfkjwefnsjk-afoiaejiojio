//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'
#define SIZE 3

char board[SIZE][SIZE];
int moves_made = 0;

// Function to initialize the game board
void initialize_board() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = EMPTY;
}

// Function to display the game board
void display_board() {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) printf("---+---+---\n");
    }
    printf("\n");
}

// Function to check for a winner
char check_winner() {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY)
            return board[i][0];
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY)
            return board[0][i];
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY)
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)
        return board[0][2];

    // No winner yet
    return EMPTY;
}

// Function to check if the board is full
int board_full() {
    return moves_made == SIZE * SIZE;
}

// Function for AI move
void ai_move() {
    int best_score = -1000;
    int move_row = -1;
    int move_col = -1;

    // Evaluate all possible moves
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = -minimax(0, 0);
                board[i][j] = EMPTY;
                if (score > best_score) {
                    best_score = score;
                    move_row = i;
                    move_col = j;
                }
            }
        }
    }

    // Make the best move
    if (move_row != -1 && move_col != -1) {
        board[move_row][move_col] = AI;
        moves_made++;
    }
}

// Minimax algorithm for decision making
int minimax(int depth, int is_ai) {
    char winner = check_winner();
    if (winner == AI) return 10 - depth;
    if (winner == PLAYER) return depth - 10;
    if (board_full()) return 0;

    if (is_ai) {
        int best_score = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    best_score = best_score > minimax(depth + 1, 0) ? best_score : minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best_score;
    } else {
        int best_score = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    best_score = best_score < minimax(depth + 1, 1) ? best_score : minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best_score;
    }
}

// Function for player's move
void player_move() {
    int row, col;
    printf("Enter your move (row and column): ");
    scanf("%d %d", &row, &col);
    while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY) {
        printf("Invalid move! Try again: ");
        scanf("%d %d", &row, &col);
    }
    board[row][col] = PLAYER;
    moves_made++;
}

int main() {
    initialize_board();
    char winner;

    while (1) {
        display_board();
        player_move();
        winner = check_winner();
        if (winner != EMPTY) break;
        if (board_full()) break;

        ai_move();
        winner = check_winner();
        if (winner != EMPTY) break;
        if (board_full()) break;
    }

    display_board();
    if (winner == PLAYER) {
        printf("Congratulations! You win!\n");
    } else if (winner == AI) {
        printf("Alas! The AI wins! Better luck next time.\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}