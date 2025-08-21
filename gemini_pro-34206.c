//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Board dimensions
#define ROWS 3
#define COLS 3

// Players
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Game states
#define GAME_IN_PROGRESS  0
#define GAME_DRAW         1
#define GAME_X_WIN        2
#define GAME_O_WIN        3

char board[ROWS][COLS];
int turn;

void init_game() {
    // Initialize the board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = ' ';
        }
    }
    
    // Set the starting player
    turn = PLAYER_X;
}

void print_board() {
    // Print the board
    printf("  1   2   3\n");
    for (int i = 0; i < ROWS; i++) {
        printf("%d", i + 1);
        for (int j = 0; j < COLS; j++) {
            printf(" | %c ", board[i][j]);
        }
        printf(" |\n");
        if (i < ROWS - 1) {
            printf("   +---+---+---+\n");
        }
    }
}

int check_winner() {
    // Check rows for a win
    for (int i = 0; i < ROWS; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0] == PLAYER_X ? GAME_X_WIN : GAME_O_WIN;
        }
    }
    
    // Check columns for a win
    for (int j = 0; j < COLS; j++) {
        if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return board[0][j] == PLAYER_X ? GAME_X_WIN : GAME_O_WIN;
        }
    }
    
    // Check diagonals for a win
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0] == PLAYER_X ? GAME_X_WIN : GAME_O_WIN;
    }
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2] == PLAYER_X ? GAME_X_WIN : GAME_O_WIN;
    }
    
    // Check for a draw
    bool draw = true;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ' ') {
                draw = false;
            }
        }
    }
    if (draw) {
        return GAME_DRAW;
    }
    
    // No winner or draw yet
    return GAME_IN_PROGRESS;
}

int minimax(int depth, bool maximizing_player) {
    // Check if the game is over
    int winner = check_winner();
    if (winner != GAME_IN_PROGRESS) {
        return winner;
    }
    
    // Get all possible moves for the current player
    int best_score = maximizing_player ? -1000 : 1000;
    int move_row = -1;
    int move_col = -1;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ' ') {
                // Make the move
                board[i][j] = maximizing_player ? PLAYER_X : PLAYER_O;
                
                // Recursively call minimax to get the best score for the next player
                int score = minimax(depth + 1, !maximizing_player);
                
                // Undo the move
                board[i][j] = ' ';
                
                // Update the best score and move if necessary
                if (maximizing_player) {
                    if (score > best_score) {
                        best_score = score;
                        move_row = i;
                        move_col = j;
                    }
                } else {
                    if (score < best_score) {
                        best_score = score;
                        move_row = i;
                        move_col = j;
                    }
                }
            }
        }
    }
    
    // If the current player is maximizing, return the best score
    // Otherwise, return the worst score
    return maximizing_player ? best_score : -best_score;
}

int get_best_move() {
    int best_score = -1000;
    int move_row = -1;
    int move_col = -1;
    
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == ' ') {
                // Make the move
                board[i][j] = PLAYER_X;
                
                // Recursively call minimax to get the best score for the next player
                int score = minimax(0, false);
                
                // Undo the move
                board[i][j] = ' ';
                
                // Update the best score and move if necessary
                if (score > best_score) {
                    best_score = score;
                    move_row = i;
                    move_col = j;
                }
            }
        }
    }
    
    return move_row * COLS + move_col;
}

void make_move(char player) {
    // Get the best move for the current player
    int move = get_best_move();
    int row = move / COLS;
    int col = move % COLS;
    
    // Make the move
    board[row][col] = player;
    
    // Swap the current player
    turn = turn == PLAYER_X ? PLAYER_O : PLAYER_X;
}

int main() {
    // Initialize the game
    init_game();
    
    // Print the initial board
    print_board();
    
    // Play the game until there is a winner or a draw
    while (check_winner() == GAME_IN_PROGRESS) {
        // Get the current player's move
        printf("Player %c's turn: ", turn);
        int move;
        scanf("%d", &move);
        
        // Convert the move from 1-based to 0-based
        move--;
        
        // Make the move
        make_move(turn);
        
        // Print the updated board
        print_board();
    }
    
    // Print the game result
    int winner = check_winner();
    if (winner == GAME_DRAW) {
        printf("Draw\n");
    } else {
        printf("Player %c wins\n", winner == GAME_X_WIN ? PLAYER_X : PLAYER_O);
    }
    
    return 0;
}