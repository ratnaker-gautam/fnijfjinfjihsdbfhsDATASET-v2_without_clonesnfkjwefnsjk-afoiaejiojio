//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

char board[3][3];
int player;

void printBoard() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int checkWin() {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
            return board[i][0];
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != ' ') {
            return board[0][j];
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
        return board[0][2];
    }

    return ' ';
}

int minimax(int depth, int maximizingPlayer) {
    int bestScore;
    if (maximizingPlayer) {
        bestScore = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'X';
                    int score = minimax(depth + 1, 0);
                    board[i][j] = ' ';
                    if (score > bestScore) {
                        bestScore = score;
                    }
                }
            }
        }
    } else {
        bestScore = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = 'O';
                    int score = minimax(depth + 1, 1);
                    board[i][j] = ' ';
                    if (score < bestScore) {
                        bestScore = score;
                    }
                }
            }
        }
    }

    return bestScore;
}

int getBestMove() {
    int bestMove = -1;
    int bestScore = -1000;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = 'X';
                int score = minimax(0, 0);
                board[i][j] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                    bestMove = i * 3 + j;
                }
            }
        }
    }

    return bestMove;
}

void playGame() {
    int winner = ' ';

    while (winner == ' ') {
        printBoard();

        if (player == 1) {
            int move;
            printf("Enter your move (0-8): ");
            scanf("%d", &move);
            int i = move / 3;
            int j = move % 3;
            if (board[i][j] == ' ') {
                board[i][j] = 'X';
                player = 2;
            } else {
                printf("Invalid move. Please try again.\n");
            }
        } else {
            int bestMove = getBestMove();
            int i = bestMove / 3;
            int j = bestMove % 3;
            board[i][j] = 'O';
            player = 1;
        }

        winner = checkWin();
    }

    printBoard();

    if (winner == 'X') {
        printf("You win! Congratulations!\n");
    } else if (winner == 'O') {
        printf("I win! Better luck next time.\n");
    } else {
        printf("The game is a draw. Well played!\n");
    }
}

int main() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' ';
        }
    }

    player = 1;

    playGame();

    return 0;
}