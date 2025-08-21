//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 1
#define PLAYER_O 2
#define EMPTY_SPOT 0

int main()
{
    // Initialize the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

    // Seed the random number generator
    srand(time(NULL));

    // Determine the player who goes first
    int player_turn = rand() % 2 == 0 ? PLAYER_X : PLAYER_O;

    // Play the game
    while (!board[1][1] && board[2][1] && board[2][2])
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_x][move_y] == EMPTY_SPOT)
        {
            // Make the move
            board[move_x][move_y] = player_turn;

            // Change the player's turn
            player_turn = (player_turn == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }
    }

    // Print the game board
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Check if the player won or if it was a draw
    if (board[1][1] == player_turn || board[2][1] == player_turn || board[2][2] == player_turn)
    {
        printf("Congratulations, %d, you won!", player_turn);
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}