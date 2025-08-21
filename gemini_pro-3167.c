//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

char board[3][3];
int player = 1; // 1 for X, 2 for O
int moves = 0;

void initBoard() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' ';
        }
    }
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < 2) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int checkWinner() {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return board[0][j];
        }
    }

    // Check diagonals
    if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }

    return 0;
}

int minimax(int depth, int alpha, int beta, int maximizingPlayer) {
    int winner = checkWinner();

    // If there is a winner, return the score
    if (winner != 0) {
        if (winner == 'X') {
            return -10;
        } else if (winner == 'O') {
            return 10;
        } else {
            return 0;
        }
    }

    // If the board is full, return a draw
    if (moves == 9) {
        return 0;
    }

    // If it is the maximizing player's turn
    if (maximizingPlayer) {
        int bestScore = -1000;

        // Loop through all possible moves
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                // If the cell is empty
                if (board[i][j] == ' ') {
                    // Place the maximizing player's symbol in the cell
                    board[i][j] = 'X';
                    moves++;

                    // Get the score of the move
                    int score = minimax(depth + 1, alpha, beta, 0);

                    // Undo the move
                    board[i][j] = ' ';
                    moves--;

                    // Update the best score
                    if (score > bestScore) {
                        bestScore = score;
                    }

                    // Alpha-beta pruning
                    if (bestScore > alpha) {
                        alpha = bestScore;
                    }
                    if (beta <= alpha) {
                        break;
                    }
                }
            }
        }

        return bestScore;
    } else {
        int bestScore = 1000;

        // Loop through all possible moves
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                // If the cell is empty
                if (board[i][j] == ' ') {
                    // Place the minimizing player's symbol in the cell
                    board[i][j] = 'O';
                    moves++;

                    // Get the score of the move
                    int score = minimax(depth + 1, alpha, beta, 1);

                    // Undo the move
                    board[i][j] = ' ';
                    moves--;

                    // Update the best score
                    if (score < bestScore) {
                        bestScore = score;
                    }

                    // Alpha-beta pruning
                    if (bestScore < beta) {
                        beta = bestScore;
                    }
                    if (beta <= alpha) {
                        break;
                    }
                }
            }
        }

        return bestScore;
    }
}

void AImove() {
    int bestScore = -1000;
    int bestMoveX = -1;
    int bestMoveY = -1;

    // Loop through all possible moves
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            // If the cell is empty
            if (board[i][j] == ' ') {
                // Place the AI's symbol in the cell
                board[i][j] = 'O';
                moves++;

                // Get the score of the move
                int score = minimax(0, -1000, 1000, 0);

                // Undo the move
                board[i][j] = ' ';
                moves--;

                // Update the best score
                if (score > bestScore) {
                    bestScore = score;
                    bestMoveX = i;
                    bestMoveY = j;
                }
            }
        }
    }

    // Place the AI's symbol in the best move
    board[bestMoveX][bestMoveY] = 'O';
    moves++;
}

void playerMove() {
    int x, y;

    do {
        printf("Enter the coordinates of your move (row, column): ");
        scanf("%d %d", &x, &y);
    } while (x < 1 || x > 3 || y < 1 || y > 3 || board[x - 1][y - 1] != ' ');

    board[x - 1][y - 1] = 'X';
    moves++;
}

int main() {
    srand(time(0));

    initBoard();
    printBoard();

    while (1) {
        // Get the player's move
        if (player == 1) {
            playerMove();
        } else {
            AImove();
        }

        // Print the board
        printBoard();

        // Check for a winner
        int winner = checkWinner();

        // If there is a winner, print the result
        if (winner != 0) {
            if (winner == 'X') {
                printf("Player X wins!\n");
            } else if (winner == 'O') {
                printf("AI wins!\n");
            }
            break;
        }

        // If the board is full, print a draw
        if (moves == 9) {
            printf("Draw!\n");
            break;
        }

        // Switch players
        player = 3 - player;
    }

    return 0;
}