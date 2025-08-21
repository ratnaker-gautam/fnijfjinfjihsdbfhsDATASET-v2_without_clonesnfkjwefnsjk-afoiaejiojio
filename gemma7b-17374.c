//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'

#define EMPTY_SPACE ' '

int main()
{
    char board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                                {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE},
                                {EMPTY_SPACE, EMPTY_SPACE, EMPTY_SPACE}};

    char current_player = PLAYER_X;
    int move_count = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (!board[1][1] && move_count < 9)
    {
        // Get the player's move
        int move_row = rand() % BOARD_SIZE;
        int move_col = rand() % BOARD_SIZE;

        // Check if the move is valid
        if (board[move_row][move_col] != EMPTY_SPACE)
        {
            continue;
        }

        // Make the move
        board[move_row][move_col] = current_player;

        // Increment the move count
        move_count++;

        // Switch the player
        current_player = (current_player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    // Game over
    if (board[1][1] == current_player)
    {
        printf("Congratulations, %c, you won!", current_player);
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}