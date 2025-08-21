//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

char board[3][3];
int player;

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
        printf(" %c | %c | %c\n", board[i][0], board[i][1], board[i][2]);
        if (i < 2) {
            printf("---+---+---\n");
        }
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
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
            return board[0][i];
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
        return board[0][2];
    }

    // No winner yet
    return ' ';
}

int minimax(int depth, char player) {
    // Check if the game is over
    int winner = checkWin();
    if (winner != ' ') {
        if (winner == player) {
            return 10;
        } else if (winner == 'T') {
            return 0;
        } else {
            return -10;
        }
    }

    // Initialize the best score
    int bestScore = (player == 'X') ? -10000 : 10000;

    // Loop through all possible moves
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            // Check if the cell is empty
            if (board[i][j] == ' ') {
                // Make the move
                board[i][j] = player;

                // Recursively call minimax to get the score of the move
                int score = minimax(depth + 1, (player == 'X') ? 'O' : 'X');

                // Undo the move
                board[i][j] = ' ';

                // Update the best score
                if (player == 'X') {
                    bestScore = fmax(bestScore, score);
                } else {
                    bestScore = fmin(bestScore, score);
                }
            }
        }
    }

    // Return the best score
    return bestScore;
}

void aiMove() {
    // Initialize the best move
    int bestMoveX = -1;
    int bestMoveY = -1;
    int bestScore = (player == 'X') ? -10000 : 10000;

    // Loop through all possible moves
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            // Check if the cell is empty
            if (board[i][j] == ' ') {
                // Make the move
                board[i][j] = player;

                // Recursively call minimax to get the score of the move
                int score = minimax(0, (player == 'X') ? 'O' : 'X');

                // Undo the move
                board[i][j] = ' ';

                // Update the best move if the score is better
                if (player == 'X') {
                    if (score > bestScore) {
                        bestMoveX = i;
                        bestMoveY = j;
                        bestScore = score;
                    }
                } else {
                    if (score < bestScore) {
                        bestMoveX = i;
                        bestMoveY = j;
                        bestScore = score;
                    }
                }
            }
        }
    }

    // Make the best move
    board[bestMoveX][bestMoveY] = player;
}

int main() {
    // Initialize the game
    initBoard();

    // Choose the starting player
    printf("Choose the starting player (X or O): ");
    char startingPlayer;
    scanf(" %c", &startingPlayer);
    player = (startingPlayer == 'X') ? 'X' : 'O';

    // Main game loop
    while (1) {
        // Print the board
        printBoard();

        // Get the player's move
        if (player == 'X') {
            printf("Player X's turn (row, column): ");
        } else {
            printf("Player O's turn (row, column): ");
        }
        int row, column;
        scanf(" %d %d", &row, &column);

        // Check if the move is valid
        if (row < 0 || row > 2 || column < 0 || column > 2 || board[row][column] != ' ') {
            printf("Invalid move. Try again.\n");
            continue;
        }

        // Make the move
        board[row][column] = player;

        // Check if the game is over
        int winner = checkWin();
        if (winner != ' ') {
            // Print the winner
            if (winner == 'X') {
                printf("Player X wins!\n");
            } else if (winner == 'O') {
                printf("Player O wins!\n");
            } else {
                printf("Tie game!\n");
            }
            break;
        }

        // Change the player
        player = (player == 'X') ? 'O' : 'X';

        // AI's turn
        aiMove();
    }

    return 0;
}