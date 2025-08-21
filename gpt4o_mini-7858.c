//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void print_board(char board[3][3]);
int check_winner(char board[3][3]);
int minimax(char board[3][3], int depth, int is_maximizing);
void ai_move(char board[3][3]);
int is_board_full(char board[3][3]);

int main() {
    char board[3][3] = { {EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY} };
    int row, col;
    int winner = 0;

    printf("Welcome to Tic Tac Toe!\n");
    print_board(board);

    while (winner == 0 && !is_board_full(board)) {
        // Player's move
        printf("Enter your move (row and column: 0-2): ");
        scanf("%d %d", &row, &col);

        if (board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            winner = check_winner(board);
            print_board(board);

            if (winner != 0) {
                break;
            }

            // AI's move
            ai_move(board);
            winner = check_winner(board);
            print_board(board);
        } else {
            printf("Cell already taken! Choose another move.\n");
        }
    }

    // Game over results
    if (winner == PLAYER) {
        printf("You win!\n");
    } else if (winner == AI) {
        printf("AI wins!\n");
    } else {
        printf("It's a draw!\n");
    }
    
    return 0;
}

void print_board(char board[3][3]) {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int check_winner(char board[3][3]) {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) {
            return (board[i][0] == PLAYER) ? PLAYER : AI;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY) {
            return (board[0][i] == PLAYER) ? PLAYER : AI;
        }
    }
    
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) {
        return (board[0][0] == PLAYER) ? PLAYER : AI;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY) {
        return (board[0][2] == PLAYER) ? PLAYER : AI;
    }
    
    return 0; // No winner
}

int minimax(char board[3][3], int depth, int is_maximizing) {
    int score = check_winner(board);

    if (score == PLAYER) return -10 + depth; // Player wins
    if (score == AI) return 10 - depth;      // AI wins
    if (is_board_full(board)) return 0;      // Draw

    if (is_maximizing) {
        int best_score = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                    if (score > best_score) best_score = score;
                }
            }
        }
        return best_score;
    } else {
        int best_score = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                    if (score < best_score) best_score = score;
                }
            }
        }
        return best_score;
    }
}

void ai_move(char board[3][3]) {
    int best_score = -1000;
    int move_row = -1;
    int move_col = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (score > best_score) {
                    best_score = score;
                    move_row = i;
                    move_col = j;
                }
            }
        }
    }
    board[move_row][move_col] = AI;
}

int is_board_full(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                return 0; // Board has empty spots
            }
        }
    }
    return 1; // Board is full
}