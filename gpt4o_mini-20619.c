//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

// Function prototypes
void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void computerMove(char board[SIZE][SIZE]);
int isDraw(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    int winner = 0;
    char playAgain;
    
    do {
        initializeBoard(board);
        printf("Welcome to Tic Tac Toe!\n");
        printf("You are 'X' and the computer is 'O'.\n");

        while (winner == 0) {
            displayBoard(board);
            playerMove(board);
            winner = checkWin(board);
            if (winner != 0) break;
            if (isDraw(board)) break;

            computerMove(board);
            winner = checkWin(board);
        }

        displayBoard(board);

        if (winner == 1) {
            printf("Congratulations! You win!\n");
        } else if (winner == -1) {
            printf("Computer wins! Better luck next time.\n");
        } else {
            printf("It's a draw!\n");
        }

        printf("Do you want to play again? (Y/N): ");
        while (getchar() != '\n'); // Clear the buffer
        scanf("%c", &playAgain);
        winner = 0;

    } while (playAgain == 'Y' || playAgain == 'y');

    printf("Thank you for playing Tic Tac Toe!\n");
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void displayBoard(char board[SIZE][SIZE]) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int checkWin(char board[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ')
            return (board[i][0] == 'X') ? 1 : -1;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ')
            return (board[0][i] == 'X') ? 1 : -1;
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ')
        return (board[0][0] == 'X') ? 1 : -1;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ')
        return (board[0][2] == 'X') ? 1 : -1;

    return 0; // No winner
}

void playerMove(char board[SIZE][SIZE]) {
    int x, y;

    while (1) {
        printf("Enter your move (row and column: 1, 2, or 3): ");
        scanf("%d %d", &x, &y);
        x--; y--; // Adjusting for 0-based index
        
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y] == ' ') {
            board[x][y] = 'X';
            break;
        } else {
            printf("Invalid move, try again.\n");
        }
    }
}

void computerMove(char board[SIZE][SIZE]) {
    int moveMade = 0;
    srand(time(NULL));

    while (!moveMade) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;

        if (board[x][y] == ' ') {
            board[x][y] = 'O';
            moveMade = 1;
        }
    }
}

int isDraw(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') return 0; // Not a draw yet
        }
    }
    return 1; // It's a draw
}