//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define EMPTY '-'
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Function declarations
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int checkWinner(char board[BOARD_SIZE][BOARD_SIZE], char player);
int isBoardFull(char board[BOARD_SIZE][BOARD_SIZE]);
void playerMove(char board[BOARD_SIZE][BOARD_SIZE], char player);
void computerMove(char board[BOARD_SIZE][BOARD_SIZE], char player);
void playGame();

int main() {
    playGame();
    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("Current board:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int checkWinner(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        // Check rows and columns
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

int isBoardFull(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void playerMove(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    int row, col;
    do {
        printf("Player %c, enter your move (row and column): ", player);
        scanf("%d %d", &row, &col);
    } while (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE || board[row][col] != EMPTY);
    board[row][col] = player;
}

void computerMove(char board[BOARD_SIZE][BOARD_SIZE], char player) {
    int row, col;
    srand(time(0));
    do {
        row = rand() % BOARD_SIZE;
        col = rand() % BOARD_SIZE;
    } while (board[row][col] != EMPTY);
    board[row][col] = player;
    printf("Computer plays at %d %d\n", row, col);
}

void playGame() {
    char board[BOARD_SIZE][BOARD_SIZE];
    int winner = 0;
    char currentPlayer = PLAYER_X;

    initializeBoard(board);
    printBoard(board);

    while (!winner && !isBoardFull(board)) {
        if (currentPlayer == PLAYER_X) {
            playerMove(board, currentPlayer);
        } else {
            computerMove(board, currentPlayer);
        }
        printBoard(board);
        winner = checkWinner(board, currentPlayer);
        currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    if (winner) {
        printf("Player %c wins!\n", (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X);
    } else {
        printf("It's a draw!\n");
    }
}