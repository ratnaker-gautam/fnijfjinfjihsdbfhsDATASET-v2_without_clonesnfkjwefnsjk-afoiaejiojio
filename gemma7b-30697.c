//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT 0
#define PLAYER_X 1
#define PLAYER_O 2

int main()
{
    // Define the tic tac toe board
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
                                {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}};

    // Initialize the game state
    int player = PLAYER_X;
    int game_over = 0;

    // Game loop
    while (!game_over)
    {
        // Get the player's move
        int move_x = -1;
        int move_y = -1;

        // Validate the move
        while (move_x < 0 || move_x >= BOARD_SIZE || move_y < 0 || move_y >= BOARD_SIZE || board[move_x][move_y] != EMPTY_SPOT)
        {
            // Get the player's move again
            printf("Invalid move. Please try again: ");
            scanf("%d %d", &move_x, &move_y);
        }

        // Make the move
        board[move_x][move_y] = player;

        // Check if the game is over
        game_over = check_game_over(board, player);

        // Switch the player
        player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    // Game over message
    printf("Game over! The winner is: %d", board[0][0] == PLAYER_X ? PLAYER_X : PLAYER_O);

    return 0;
}

int check_game_over(int **board, int player)
{
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
        {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[j][0] == player && board[j][1] == player && board[j][2] == player)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return 1;
    }

    // If all cells are occupied and there is no winner, the game is over
    return 0;
}