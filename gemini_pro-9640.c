//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Board dimensions
#define ROWS 3
#define COLS 3

// Game state
#define HUMAN 1
#define AI 2
#define DRAW 3
#define RUNNING 4

// Board representation
char board[ROWS][COLS];

// Function prototypes
void print_board();
int check_win();
void human_move();
void ai_move();
int minimax(int depth, int player);

// Main function
int main() {
    // Initialize the board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = ' ';
        }
    }

    // Print the initial board
    print_board();

    // Game loop
    int game_state = RUNNING;
    while (game_state == RUNNING) {
        // Get human move
        human_move();

        // Check if human won
        game_state = check_win();
        if (game_state != RUNNING) {
            break;
        }

        // Get AI move
        ai_move();

        // Check if AI won
        game_state = check_win();
        if (game_state != RUNNING) {
            break;
        }
    }

    // Print the final board
    print_board();

    // Print the game result
    switch (game_state) {
        case HUMAN:
            printf("You win!\n");
            break;
        case AI:
            printf("AI wins!\n");
            break;
        case DRAW:
            printf("It's a draw!\n");
            break;
    }

    return 0;
}

// Function to print the board
void print_board() {
    printf("\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if the game is over
int check_win() {
    // Check rows
    for (int i = 0; i < ROWS; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
            return board[i][0] == 'X' ? HUMAN : AI;
        }
    }

    // Check columns
    for (int j = 0; j < COLS; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != ' ') {
            return board[0][j] == 'X' ? HUMAN : AI;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
        return board[0][0] == 'X' ? HUMAN : AI;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
        return board[0][2] == 'X' ? HUMAN : AI;
    }

    // Check if the board is full
    int full = 1;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ' ') {
                full = 0;
            }
        }
    }
    if (full) {
        return DRAW;
    }

    // Otherwise, the game is still running
    return RUNNING;
}

// Function to get human move
void human_move() {
    int row, col;

    do {
        printf("Enter your move (row, col): ");
        scanf("%d %d", &row, &col);
    } while (row < 1 || row > ROWS || col < 1 || col > COLS || board[row - 1][col - 1] != ' ');

    board[row - 1][col - 1] = 'X';
}

// Function to get AI move
void ai_move() {
    // Get the best move using minimax
    int best_score = -1000;
    int best_move[2];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'O';
                int score = minimax(0, AI);
                board[i][j] = ' ';
                if (score > best_score) {
                    best_score = score;
                    best_move[0] = i;
                    best_move[1] = j;
                }
            }
        }
    }

    // Make the best move
    board[best_move[0]][best_move[1]] = 'O';
}

// Minimax function
int minimax(int depth, int player) {
    // Check if the game is over
    int game_state = check_win();
    if (game_state != RUNNING) {
        return game_state == AI ? 1 : -1;
    }

    // Get all possible moves
    int moves[ROWS * COLS][2];
    int num_moves = 0;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ' ') {
                moves[num_moves][0] = i;
                moves[num_moves][1] = j;
                num_moves++;
            }
        }
    }

    // Evaluate all possible moves
    int best_score;
    if (player == AI) {
        best_score = -1000;
        for (int i = 0; i < num_moves; i++) {
            board[moves[i][0]][moves[i][1]] = 'O';
            int score = minimax(depth + 1, HUMAN);
            board[moves[i][0]][moves[i][1]] = ' ';
            if (score > best_score) {
                best_score = score;
            }
        }
    } else {
        best_score = 1000;
        for (int i = 0; i < num_moves; i++) {
            board[moves[i][0]][moves[i][1]] = 'X';
            int score = minimax(depth + 1, AI);
            board[moves[i][0]][moves[i][1]] = ' ';
            if (score < best_score) {
                best_score = score;
            }
        }
    }

    return best_score;
}