//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("   0 1 2\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isWinner(char board[SIZE][SIZE], char player) {
    // Check rows
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < SIZE; j++) {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
        return 1;
    }
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
        return 1;
    }

    return 0;
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    printf("In this barren wasteland, where hope is scarce, an idea brews in your mind.\n");
    printf("Enter your move (row and column): ");
    scanf("%d %d", &row, &col);

    while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != EMPTY) {
        printf("That place is occupied or out of range! Try again, survivor.\n");
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
    }

    board[row][col] = PLAYER;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    if (isWinner(board, AI)) return 10 - depth;
    if (isWinner(board, PLAYER)) return depth - 10;
    if (isBoardFull(board)) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                    if (score > bestScore) {
                        bestScore = score;
                    }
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
                    int score = minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                    if (score < bestScore) {
                        bestScore = score;
                    }
                }
            }
        }
        return bestScore;
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int bestScore = -1000;
    int moveRow = -1;
    int moveCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }

    board[moveRow][moveCol] = AI;
    printf("A sinister AI has marked its territory at (%d, %d).\n", moveRow, moveCol);
}

int main() {
    srand(time(0));
    char board[SIZE][SIZE];
    initializeBoard(board);
    
    printf("Welcome to the Post-Apocalyptic Tic Tac Toe!\n");
    printf("You will be the 'X', and the remnants of AI will be 'O'.\n");

    while (1) {
        printBoard(board);
        playerMove(board);
        if (isWinner(board, PLAYER)) {
            printBoard(board);
            printf("You have claimed victory! Humanity reigns once more!\n");
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a desolate draw! No winner here...\n");
            break;
        }
        
        aiMove(board);
        if (isWinner(board, AI)) {
            printBoard(board);
            printf("The AI has outsmarted you! You're just a lost survivor now...\n");
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a desolate draw! No winner here...\n");
            break;
        }
    }
    
    return 0;
}