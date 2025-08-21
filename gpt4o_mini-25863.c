//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

// Function Prototypes
void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int isWinner(char board[SIZE][SIZE], char player);
int isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int findBestMove(char board[SIZE][SIZE]);
void cyberpunkArt();
void delay(int seconds);

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    cyberpunkArt();

    printf("Welcome to Cyber Tic Tac Toe!\n");
    printf("You are 'X' and the AI is 'O'.\n\n");

    while (1) {
        printBoard(board);
        playerMove(board);
        if (isWinner(board, PLAYER)) {
            printBoard(board);
            printf("You are the KING of the neon streets!\n");
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw! The city echoes with silence...\n");
            break;
        }

        aiMove(board);
        if (isWinner(board, AI)) {
            printBoard(board);
            printf("The AI, as cold as steel, takes the victory!\n");
            break;
        }
        if (isBoardFull(board)) {
            printBoard(board);
            printf("It's a draw! The neon lights fade...\n");
            break;
        }
    }

    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\033[1;34m"); // Set text color to neon blue
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("-----------\n");
        }
    }
    printf("\033[0m"); // Reset text color
}

int isWinner(char board[SIZE][SIZE], char player) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player) return 1;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player) return 1;
    }
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player) return 1;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player) return 1;

    return 0;
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return 0;
        }
    }
    return 1;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column: 0-2): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("\033[1;31mInvalid move! Try again.\033[0m\n", row, col); // Red error message
        }
    }
}

void aiMove(char board[SIZE][SIZE]) {
    printf("The AI is calculating...\n");
    delay(1);
    int bestMove = findBestMove(board);
    board[bestMove / SIZE][bestMove % SIZE] = AI;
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
                    if (score > bestScore) bestScore = score;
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
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

int findBestMove(char board[SIZE][SIZE]) {
    int bestVal = -1000, bestMove = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveVal = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (moveVal > bestVal) {
                    bestMove = i * SIZE + j;
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

void cyberpunkArt() {
    printf("        .-.:     :.        \n");
    printf("      .-'   '._.'   '-.    \n");
    printf("    .'                    '.  \n");
    printf("   /         Cyber         \\ \n");
    printf("  |         Tic Tac        | \n");
    printf("   \\       Toe AI         /  \n");
    printf("    '._                  _.'  \n");
    printf("       '-.___________.-'      \n");
}

void delay(int seconds) {
    int milliseconds = 1000 * seconds;
    clock_t start_time = clock();
    while (clock() < start_time + milliseconds);
}