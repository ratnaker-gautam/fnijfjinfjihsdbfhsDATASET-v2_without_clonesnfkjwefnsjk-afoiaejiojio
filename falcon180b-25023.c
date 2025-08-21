//Falcon-180B DATASET v1.0 Category: Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

// Function to generate a random number between 1 and 6 (for dice)
int rollDice() {
    return rand() % 6 + 1;
}

// Function to print the game board
void printBoard(int board[MAX][MAX]) {
    int i, j;
    for(i = 0; i < MAX; i++) {
        for(j = 0; j < MAX; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to initialize the game board
void initBoard(int board[MAX][MAX]) {
    int i, j;
    for(i = 0; i < MAX; i++) {
        for(j = 0; j < MAX; j++) {
            board[i][j] = 0;
        }
    }
}

// Function to check if there is a winner
int checkWinner(int board[MAX][MAX]) {
    int i, j;

    // Check rows
    for(i = 0; i < MAX; i++) {
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return 1;
        }
    }

    // Check columns
    for(j = 0; j < MAX; j++) {
        if(board[0][j] == board[1][j] && board[1][j] == board[2][j]) {
            return 1;
        }
    }

    // Check diagonals
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return 1;
    }

    if(board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

// Function to check if the move is valid
int isValidMove(int board[MAX][MAX], int row, int col) {
    if(row >= 0 && row < MAX && col >= 0 && col < MAX && board[row][col] == 0) {
        return 1;
    }
    return 0;
}

int main() {
    int board[MAX][MAX] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    int player = 1;
    int choice;
    int i, j;

    srand(time(NULL));

    initBoard(board);

    while(1) {
        system("clear");
        printf("Player 1: X and Player 2: O\n");
        printBoard(board);

        if(checkWinner(board) == 1) {
            printf("\nPlayer %d wins!!!\n", player);
            break;
        }

        if(player % 2 == 1) {
            printf("\nPlayer %d's turn\n", player);
        } else {
            printf("\nPlayer %d's turn\n", player);
        }

        printf("Enter your choice of row and column: ");
        scanf("%d %d", &i, &j);

        if(isValidMove(board, i, j) == 0) {
            printf("\nInvalid move. Try again.\n");
            continue;
        }

        board[i][j] = (player % 2) + 1;

        if(checkWinner(board) == 1) {
            printf("\nPlayer %d wins!!!\n", player);
            break;
        }

        player++;
    }

    return 0;
}