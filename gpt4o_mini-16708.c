//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

// Function prototypes
void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int checkWinner(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE], char player);
void computerMove(char board[SIZE][SIZE], char player);

int main() {
    char board[SIZE][SIZE];
    char player = 'X', computer = 'O';
    int result = 0;

    initializeBoard(board);
    printf("Welcome to the Tic-Tac-Toe Game!\n");
    printBoard(board);

    while (1) {
        playerMove(board, player);
        printBoard(board);
        result = checkWinner(board);
        if (result != 0) break;
        if (isBoardFull(board)) break;

        computerMove(board, computer);
        printBoard(board);
        result = checkWinner(board);
        if (result != 0) break;
        if (isBoardFull(board)) break;
    }

    if (result == 1) {
        printf("Congratulations! You win!\n");
    } else if (result == -1) {
        printf("Computer wins! Better luck next time!\n");
    } else {
        printf("It's a tie!\n");
    }
    
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

int checkWinner(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        // Check rows
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
            return (board[i][0] == 'X') ? 1 : -1;
        }
        // Check columns
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
            return (board[0][i] == 'X') ? 1 : -1;
        }
    }
    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
        return (board[0][0] == 'X') ? 1 : -1;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
        return (board[0][2] == 'X') ? 1 : -1;
    }
    return 0;  // No winner yet
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0;  // Board is not full
            }
        }
    }
    return 1;  // Board is full
}

void playerMove(char board[SIZE][SIZE], char player) {
    int row, col;
    printf("Enter your move (row and column 0 indexed): ");
    scanf("%d %d", &row, &col);
    while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != ' ') {
        printf("Invalid move. Please enter again: ");
        scanf("%d %d", &row, &col);
    }
    board[row][col] = player;
}

void computerMove(char board[SIZE][SIZE], char player) {
    srand(time(NULL));
    int row, col;
    do {
        row = rand() % SIZE;
        col = rand() % SIZE;
    } while (board[row][col] != ' ');
    board[row][col] = player;
    printf("Computer placed '%c' in position (%d, %d)\n", player, row, col);
}