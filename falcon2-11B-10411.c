//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: future-proof
#include <stdio.h>
#include <stdbool.h>

#define MAX_LENGTH 3
#define EMPTY -1
#define PLAYER_X 1
#define PLAYER_O 2

// A function to check whether a given position is empty
bool isEmpty(int board[MAX_LENGTH][MAX_LENGTH], int row, int col) {
    return board[row][col] == EMPTY;
}

// A function to print the current state of the board
void printBoard(int board[MAX_LENGTH][MAX_LENGTH]) {
    printf("   |   |   \n");
    printf(" %c | %c | %c \n", board[0][0], board[0][1], board[0][2]);
    printf("   |   |   \n");
    printf("-----------\n");
    printf("   |   |   \n");
    printf(" %c | %c | %c \n", board[1][0], board[1][1], board[1][2]);
    printf("   |   |   \n");
    printf("-----------\n");
    printf("   |   |   \n");
    printf(" %c | %c | %c \n", board[2][0], board[2][1], board[2][2]);
    printf("   |   |   \n");
}

// A function to make a move on the board
void makeMove(int board[MAX_LENGTH][MAX_LENGTH], int row, int col, int player) {
    board[row][col] = player;
}

// A function to check whether a player has won
bool hasWon(int board[MAX_LENGTH][MAX_LENGTH], int player) {
    // Check rows
    for (int i = 0; i < MAX_LENGTH; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0]!= EMPTY) {
            return true;
        }
    }

    // Check columns
    for (int i = 0; i < MAX_LENGTH; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i]!= EMPTY) {
            return true;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0]!= EMPTY) {
        return true;
    }

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2]!= EMPTY) {
        return true;
    }

    return false;
}

// A function to get the next move for the AI
int getNextMove(int board[MAX_LENGTH][MAX_LENGTH]) {
    int bestScore = -10000;
    int bestMove = EMPTY;

    // Iterate over all possible moves
    for (int i = 0; i < MAX_LENGTH; i++) {
        for (int j = 0; j < MAX_LENGTH; j++) {
            // Make the move
            int newBoard[MAX_LENGTH][MAX_LENGTH];
            for (int k = 0; k < MAX_LENGTH; k++) {
                for (int l = 0; l < MAX_LENGTH; l++) {
                    newBoard[k][l] = board[k][l];
                }
            }
            newBoard[i][j] = PLAYER_X;

            // Check if the player has won
            if (hasWon(newBoard, PLAYER_X)) {
                return i * MAX_LENGTH + j;
            }

            // Check if the AI has won
            if (hasWon(newBoard, PLAYER_O)) {
                continue;
            }

            // Recurse to get the best move for the AI
            int score = getNextMove(newBoard);
            if (score > bestScore) {
                bestScore = score;
                bestMove = i * MAX_LENGTH + j;
            }
        }
    }

    return bestMove;
}

int main() {
    int board[MAX_LENGTH][MAX_LENGTH] = {{EMPTY, EMPTY, EMPTY},
                                     {EMPTY, EMPTY, EMPTY},
                                     {EMPTY, EMPTY, EMPTY}};

    // Print the initial state of the board
    printf("Initial board:\n");
    printBoard(board);

    // AI move
    int aiMove = getNextMove(board);
    printf("AI move: (%d, %d)\n", aiMove / MAX_LENGTH, aiMove % MAX_LENGTH);

    // Player move
    int playerMove = getNextMove(board);
    printf("Player move: (%d, %d)\n", playerMove / MAX_LENGTH, playerMove % MAX_LENGTH);

    // Print the final state of the board
    printf("Final board:\n");
    printBoard(board);

    return 0;
}