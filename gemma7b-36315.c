//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Alan Turing
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = { 0 };
    int player = 1;
    int move = 0;
    int win = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Loop until the game is won or there is a draw
    while (!win && move < BOARD_SIZE * BOARD_SIZE)
    {
        // Get the move of the player
        move = rand() % BOARD_SIZE * BOARD_SIZE;

        // If the move is valid, make it
        if (board[move / BOARD_SIZE][move % BOARD_SIZE] == 0)
        {
            board[move / BOARD_SIZE][move % BOARD_SIZE] = player;
            player = (player == 1) ? 2 : 1;
        }
    }

    // Check if the player has won or there has been a draw
    win = (board[0][0] == board[0][1] && board[0][0] == board[0][2]) ||
        (board[1][0] == board[1][1] && board[1][0] == board[1][2]) ||
        (board[2][0] == board[2][1] && board[2][0] == board[2][2]) ||
        (board[0][0] == board[1][0] && board[0][0] == board[2][0]) ||
        (board[0][1] == board[1][1] && board[0][1] == board[2][1]) ||
        (board[0][2] == board[1][2] && board[0][2] == board[2][2]) ||
        (board[0][0] == board[1][1] && board[0][0] == board[2][2]) ||
        (board[0][2] == board[1][1] && board[0][2] == board[2][0]);

    // Print the game board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Print the winner or draw message
    if (win)
    {
        printf("Winner: Player %d\n", player);
    }
    else
    {
        printf("Draw\n");
    }

    return 0;
}