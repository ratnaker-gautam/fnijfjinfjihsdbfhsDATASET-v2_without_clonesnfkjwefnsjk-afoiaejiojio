//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to check if a given position is free or not
int isFree(int board[3][3], int i, int j) {
    return (board[i][j] == 0);
}

// Function to place X at the given position
void placeX(int board[3][3], int i, int j) {
    board[i][j] = 1;
}

// Function to place O at the given position
void placeO(int board[3][3], int i, int j) {
    board[i][j] = 2;
}

// Function to check if a given position is a winning position for X
int isWinner(int board[3][3], int i, int j) {
    // Check rows
    if (board[i][j] == board[i][j+1] && board[i][j] == board[i][j+2] && board[i][j]!= 0)
        return 1;

    // Check columns
    if (board[i][j] == board[i+1][j] && board[i][j] == board[i+2][j] && board[i][j]!= 0)
        return 1;

    // Check diagonals
    if (board[i][j] == board[i+1][j+1] && board[i][j] == board[i+2][j+2] && board[i][j]!= 0)
        return 1;

    return 0;
}

// Function to check if the game is a draw
int isDraw(int board[3][3]) {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0]!= 0 && board[i][0] == board[i][1] && board[i][0] == board[i][2])
            return 1;
        if (board[0][i]!= 0 && board[0][i] == board[1][i] && board[0][i] == board[2][i])
            return 1;
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j]!= 0 && board[0][j] == board[1][j] && board[0][j] == board[2][j])
            return 1;
        if (board[j][0]!= 0 && board[j][0] == board[j+1][0] && board[j][0] == board[j+2][0])
            return 1;
    }

    // Check diagonals
    if (board[0][0]!= 0 && board[0][0] == board[1][1] && board[0][0] == board[2][2])
        return 1;
    if (board[0][2]!= 0 && board[0][2] == board[1][1] && board[0][2] == board[2][0])
        return 1;

    return 0;
}

// Function to play a game of Tic Tac Toe
int ticTacToe(int board[3][3]) {
    // Initialize game state
    int player = 0; // 0 - X, 1 - O
    int winner = 0; // 0 - No winner, 1 - X, 2 - O
    int moves = 0; // Number of moves made

    // Play the game
    while (winner == 0 && moves < 9) {
        // Prompt the player
        if (player == 0)
            printf("Player 1 (X), please enter your move (0-2): ");
        else
            printf("Player 2 (O), please enter your move (0-2): ");
        int move;
        if (scanf("%d", &move)!= 1)
            continue;

        // Check if the move is valid
        if (move > 2 ||!isFree(board, move / 3, move % 3)) {
            printf("Invalid move! Please try again.\n");
            continue;
        }

        // Place the player's symbol at the chosen position
        if (player == 0)
            placeX(board, move / 3, move % 3);
        else
            placeO(board, move / 3, move % 3);

        // Check if the game is over
        if (isWinner(board, move / 3, move % 3))
            winner = 1 - player;
        else if (isDraw(board))
            winner = 0;

        // Switch player
        player = 1 - player;
        moves++;
    }

    // Display the final state of the board
    printf("\nGame over!\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c", board[i][j] == 1? 'X' : (board[i][j] == 2? 'O' : '.'));
        }
        printf("\n");
    }

    // Determine the winner
    if (winner == 1)
        printf("Player 1 (X) wins!\n");
    else if (winner == 2)
        printf("Player 2 (O) wins!\n");
    else
        printf("It's a draw!\n");

    return winner;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    // Create the game board
    int board[3][3];
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = rand() % 3;
        }
    }

    // Play the game
    int result = ticTacToe(board);

    // Display the result
    printf("The result is %d.\n", result);

    return 0;
}