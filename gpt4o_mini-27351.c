//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: scientific
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

void initialize_board(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

int check_winner(char board[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) {
            return (board[i][0] == PLAYER) ? 1 : 2;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY) {
            return (board[0][i] == PLAYER) ? 1 : 2;
        }
    }
    
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) {
        return (board[0][0] == PLAYER) ? 1 : 2;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY) {
        return (board[0][2] == PLAYER) ? 1 : 2;
    }
    
    return 0; // No winner
}

int is_board_full(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return 0; // Found an empty space
        }
    }
    return 1; // Board is full
}

void player_turn(char board[SIZE][SIZE]) {
    int row, col;
    do {
        printf("Enter your move (row and column from 1 to 3): ");
        scanf("%d %d", &row, &col);
        row -= 1;
        col -= 1;
    } while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY);
    board[row][col] = PLAYER;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int score = check_winner(board);
    if (score == 1) return -10 + depth; // Player wins
    if (score == 2) return 10 - depth;  // AI wins
    if (is_board_full(board)) return 0; // Draw

    if (isMaximizing) {
        int bestVal = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    bestVal = (bestVal > minimax(board, depth + 1, 0)) ? bestVal : minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY; // Undo move
                }
            }
        }
        return bestVal;
    } else {
        int bestVal = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    bestVal = (bestVal < minimax(board, depth + 1, 1)) ? bestVal : minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY; // Undo move
                }
            }
        }
        return bestVal;
    }
}

void ai_turn(char board[SIZE][SIZE]) {
    int bestVal = -1000;
    int bestMoveRow = -1;
    int bestMoveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveVal = minimax(board, 0, 0);
                board[i][j] = EMPTY;

                if (moveVal > bestVal) {
                    bestMoveRow = i;
                    bestMoveCol = j;
                    bestVal = moveVal;
                }
            }
        }
    }
    
    board[bestMoveRow][bestMoveCol] = AI;
}

int main() {
    char board[SIZE][SIZE];
    initialize_board(board);
    int winner = 0;

    printf("Welcome to the Tic Tac Toe Game! You are 'X' and AI is 'O'.\n");
    print_board(board);

    while (winner == 0 && !is_board_full(board)) {
        player_turn(board);
        print_board(board);
        winner = check_winner(board);
        if (winner != 0 || is_board_full(board)) break; // Check for winner or full board after player move

        ai_turn(board);
        print_board(board);
        winner = check_winner(board);
    }

    if (winner == 1) {
        printf("Congratulations! You have won!\n");
    } else if (winner == 2) {
        printf("AI wins! Better luck next time.\n");
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}