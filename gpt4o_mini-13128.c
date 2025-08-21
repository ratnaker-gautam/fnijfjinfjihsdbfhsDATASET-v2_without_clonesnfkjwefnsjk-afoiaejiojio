//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3 // Size of the Tic Tac Toe Board
#define EMPTY ' ' // Empty cell representation
#define PLAYER 'X' // Player's marker
#define AI 'O' // AI's marker

char board[SIZE][SIZE];

// Function to initialize the board
void initialize_board() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

// Function to print the board
void print_board() {
    printf("     0   1   2\n");
    for (int i = 0; i < SIZE; i++) {
        printf("   +---+---+---+\n");
        printf(" %d |", i);
        for (int j = 0; j < SIZE; j++) {
            printf(" %c |", board[i][j]);
        }
        printf("\n");
    }
    printf("   +---+---+---+\n");
}

// Function to check for a winner
char check_winner() {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) {
            return board[i][0];
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY) {
            return board[0][i];
        }
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY) {
        return board[0][2];
    }
    return EMPTY;
}

// Function to check if the board is full
int is_full() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0; // There is still space available
            }
        }
    }
    return 1; // Board is full
}

// Function to get the best move for AI using the Minimax algorithm
int minimax(int depth, int isMaximizing) {
    char winner = check_winner();
    if (winner == AI) return 10 - depth;
    else if (winner == PLAYER) return depth - 10;
    else if (is_full()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY; // Undo move
                    bestScore = (score > bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY; // Undo move
                    bestScore = (score < bestScore) ? score : bestScore;
                }
            }
        }
        return bestScore;
    }
}

// Function for AI to make a move
void ai_move() {
    int bestScore = -1000;
    int move[2] = {-1, -1};
    
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(0, 0);
                board[i][j] = EMPTY; // Undo move
                if (score > bestScore) {
                    bestScore = score;
                    move[0] = i;
                    move[1] = j;
                }
            }
        }
    }
    if (move[0] != -1 && move[1] != -1) {
        board[move[0]][move[1]] = AI;
    }
}

// Function for player's move
void player_move() {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}

// Main game loop
int main() {
    srand(time(NULL)); // Seed for random number generation
    initialize_board();
    char winner = EMPTY;
    
    while (1) {
        print_board();
        player_move();
        winner = check_winner();
        if (winner != EMPTY) break;
        if (is_full()) break;

        ai_move();
        winner = check_winner();
        if (winner != EMPTY) break;
        if (is_full()) break;
    }
    
    print_board();
    if (winner == PLAYER) {
        printf("Congratulations! You win!\n");
    } else if (winner == AI) {
        printf("AI wins! Better luck next time!\n");
    } else {
        printf("It's a tie!\n");
    }
    
    return 0;
}