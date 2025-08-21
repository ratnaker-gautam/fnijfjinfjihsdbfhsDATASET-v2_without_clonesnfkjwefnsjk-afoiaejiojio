//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: single-threaded
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2
#define EMPTY_SPOT 0

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = { EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT,
                              EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT,
                              EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT };

    int player = PLAYER_X;
    int move_count = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Loop until the game is over
    while (!board[1][1] && move_count < 9)
    {
        // Get the move
        int move = rand() % 9;

        // If the move is valid, make it
        if (board[move / BOARD_SIZE][move % BOARD_SIZE] == EMPTY_SPOT)
        {
            board[move / BOARD_SIZE][move % BOARD_SIZE] = player;
            move_count++;
        }

        // Switch the player
        player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    // Print the board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }

        printf("\n");
    }

    // Print the winner or draw
    if (board[1][1] == PLAYER_X)
    {
        printf("Player X won!");
    }
    else if (board[1][1] == PLAYER_O)
    {
        printf("Player O won!");
    }
    else
    {
        printf("Draw!");
    }

    return 0;
}