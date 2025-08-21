//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3

// Function prototypes
void displayBoard(char board[SIZE][SIZE]);
void initializeBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
int isFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
int bestMove(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);
int score(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);

    printf("Welcome, dear Watson, to a game of Tic Tac Toe.\n");
    displayBoard(board);

    while (1) {
        playerMove(board);
        displayBoard(board);
        if (checkWin(board) == 1) {
            printf("Alas! You have emerged victorious!\n");
            break;
        }
        if (isFull(board)) {
            printf("It appears we have a stalemate. No winners today!\n");
            break;
        }

        printf("Now, it is my turn...\n");
        aiMove(board);
        displayBoard(board);
        if (checkWin(board) == -1) {
            printf("Ha! I, Sherlock Holmes, triumph once more!\n");
            break;
        }
        if (isFull(board)) {
            printf("It appears we have a stalemate. No winners today!\n");
            break;
        }
    }

    return 0;
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("Current Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = '-';
}

int checkWin(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != '-')
            return (board[i][0] == 'X') ? 1 : -1;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != '-')
            return (board[0][i] == 'X') ? 1 : -1;
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != '-')
        return (board[0][0] == 'X') ? 1 : -1;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != '-')
        return (board[0][2] == 'X') ? 1 : -1;

    return 0;
}

int isFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (board[i][j] == '-')
                return 0;
    return 1;
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    printf("Make your move (row and column between 0 and 2): ");
    scanf("%d %d", &row, &col);
    while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != '-') {
        printf("Invalid move! Please choose again: ");
        scanf("%d %d", &row, &col);
    }
    board[row][col] = 'X';
}

void aiMove(char board[SIZE][SIZE]) {
    int move = bestMove(board);
    int row = move / SIZE;
    int col = move % SIZE;
    board[row][col] = 'O';
}

int bestMove(char board[SIZE][SIZE]) {
    int bestValue = -1000;
    int bestMove = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == '-') {
                board[i][j] = 'O';
                int moveValue = minimax(board, 0, 0);
                board[i][j] = '-';
                if (moveValue > bestValue) {
                    bestMove = i * SIZE + j;
                    bestValue = moveValue;
                }
            }
        }
    }
    return (bestMove != -1) ? bestMove : 0;
}

int minimax(char board[SIZE][SIZE], int depth, int isMaximizing) {
    int boardScore = score(board);
    if (boardScore == 10) return boardScore - depth;
    if (boardScore == -10) return boardScore + depth;
    if (isFull(board)) return 0;

    if (isMaximizing) {
        int best = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == '-') {
                    board[i][j] = 'O';
                    best = (best > minimax(board, depth + 1, !isMaximizing)) ? best : minimax(board, depth + 1, !isMaximizing);
                    board[i][j] = '-';
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == '-') {
                    board[i][j] = 'X';
                    best = (best < minimax(board, depth + 1, !isMaximizing)) ? best : minimax(board, depth + 1, !isMaximizing);
                    board[i][j] = '-';
                }
            }
        }
        return best;
    }
}

int score(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            if (board[i][0] == 'O') return 10;
            else if (board[i][0] == 'X') return -10;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            if (board[0][i] == 'O') return 10;
            else if (board[0][i] == 'X') return -10;
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == 'O') return 10;
        else if (board[0][0] == 'X') return -10;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == 'O') return 10;
        else if (board[0][2] == 'X') return -10;
    }
    return 0;
}