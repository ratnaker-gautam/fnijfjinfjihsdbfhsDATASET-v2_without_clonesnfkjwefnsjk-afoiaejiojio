//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

char board[3][3];

// Function prototypes
void initializeBoard();
void printBoard();
int checkWin(char player);
int isBoardFull();
void playerMove();
void aiMove();
int minimax(int depth, int isMaximizing);
int findBestMove();

void drawFunkyLines() {
    printf("~~~~~~~~~~~~~~\n");
    printf("X O X O X O X\n");
}

int main() {
    printf("Welcome to Surrealist Tic Tac Toe!\n");
    printf("A dance of symbols, embrace the chaos!\n");

    initializeBoard();
    
    while (1) {
        printBoard();
        if (checkWin(PLAYER)) {
            printf("You, dear traveler, have triumphed amidst the absurd!\n");
            break;
        }
        if (isBoardFull()) {
            printf("The canvas is full, yet no masterpiece was born.\n");
            break;
        }

        playerMove();
        printBoard();

        if (checkWin(PLAYER)) {
            printf("You, dear traveler, have triumphed amidst the absurd!\n");
            break;
        }
        if (isBoardFull()) {
            printf("The canvas is full, yet no masterpiece was born.\n");
            break;
        }

        aiMove();
    }

    printBoard();
    printf("The curtain draws to a close...\n");
    return 0;
}

void initializeBoard() {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            board[row][col] = EMPTY;
        }
    }
}

void printBoard() {
    printf("The vibrant board of dreams:\n");
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            printf(" %c ", board[row][col]);
            if (col < 2) printf("|");
        }
        printf("\n");
        if (row < 2) drawFunkyLines();
    }
}

int checkWin(char player) {
    // Check rows and columns
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return 1;
        }
    }
    
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1;
    }

    return 0;
}

int isBoardFull() {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (board[row][col] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void playerMove() {
    int row, col;
    while (1) {
        printf("Inscribe your mark (row and column from 0 to 2, space is but a fleeting shadow): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        }
        printf("The void is unforgiving; try again.\n");
    }
}

void aiMove() {
    printf("The AI, a distant star in the surreal web, descends... \n");
    int bestMove = findBestMove();
    board[bestMove / 3][bestMove % 3] = AI;
}

int minimax(int depth, int isMaximizing) {
    if (checkWin(AI)) {
        return 10 - depth; // AI wins
    } else if (checkWin(PLAYER)) {
        return depth - 10; // Player wins
    } else if (isBoardFull()) {
        return 0; // Draw
    }

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 9; i++) {
            int row = i / 3, col = i % 3;
            if (board[row][col] == EMPTY) {
                board[row][col] = AI;
                int score = minimax(depth + 1, 0);
                board[row][col] = EMPTY; // Undo
                bestScore = bestScore > score ? bestScore : score;
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < 9; i++) {
            int row = i / 3, col = i % 3;
            if (board[row][col] == EMPTY) {
                board[row][col] = PLAYER;
                int score = minimax(depth + 1, 1);
                board[row][col] = EMPTY; // Undo
                bestScore = bestScore < score ? bestScore : score;
            }
        }
        return bestScore;
    }
}

int findBestMove() {
    int bestScore = -1000;
    int move = -1;
    for (int i = 0; i < 9; i++) {
        int row = i / 3, col = i % 3;
        if (board[row][col] == EMPTY) {
            board[row][col] = AI;
            int score = minimax(0, 0);
            board[row][col] = EMPTY; // Undo
            if (score > bestScore) {
                bestScore = score;
                move = i;
            }
        }
    }
    return move;
}