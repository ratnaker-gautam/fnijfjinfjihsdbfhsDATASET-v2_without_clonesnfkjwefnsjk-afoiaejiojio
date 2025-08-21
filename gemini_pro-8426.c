//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 3
#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

char board[BOARD_SIZE][BOARD_SIZE];
int player;

void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void print_board() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf(" %c | %c | %c ", board[i][0], board[i][1], board[i][2]);
        if (i != BOARD_SIZE - 1) {
            printf("\n---|---|---\n");
        }
    }
    printf("\n");
}

int check_winner() {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // Check columns
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }

    // Check diagonals
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    // No winner yet
    return EMPTY;
}

int minimax(int depth, int maximizingPlayer) {
    // Check if game is over
    int winner = check_winner();
    if (winner != EMPTY) {
        if (winner == PLAYER1) {
            return -1;
        } else if (winner == PLAYER2) {
            return 1;
        } else {
            return 0;
        }
    }

    // Find all possible moves
    int bestScore;
    if (maximizingPlayer) {
        bestScore = -1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER1;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                    if (score > bestScore) {
                        bestScore = score;
                    }
                }
            }
        }
    } else {
        bestScore = 1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER2;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                    if (score < bestScore) {
                        bestScore = score;
                    }
                }
            }
        }
    }

    // Return best score for this position
    return bestScore;
}

void ai_move() {
    // Find the best move using minimax
    int bestScore = -1000;
    int bestMoveX, bestMoveY;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER2;
                int score = minimax(0, 0);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    bestMoveX = i;
                    bestMoveY = j;
                }
            }
        }
    }

    // Make the best move
    board[bestMoveX][bestMoveY] = PLAYER2;
}

int main() {
    // Initialize the game
    init_board();

    // Player 1 starts first
    player = PLAYER1;

    // Main game loop
    while (1) {
        // Print the board
        print_board();

        // Check for winner
        int winner = check_winner();
        if (winner != EMPTY) {
            if (winner == PLAYER1) {
                printf("Player 1 wins!\n");
            } else if (winner == PLAYER2) {
                printf("Player 2 wins!\n");
            } else {
                printf("Tie!\n");
            }
            break;
        }

        // Get player input
        if (player == PLAYER1) {
            int x, y;
            printf("Player 1, enter your move (row, column): ");
            scanf("%d %d", &x, &y);
            while (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE || board[x][y] != EMPTY) {
                printf("Invalid move. Please enter a valid move (row, column): ");
                scanf("%d %d", &x, &y);
            }
            board[x][y] = PLAYER1;
        } else {
            ai_move();
        }

        // Switch players
        player = (player == PLAYER1) ? PLAYER2 : PLAYER1;
    }

    return 0;
}