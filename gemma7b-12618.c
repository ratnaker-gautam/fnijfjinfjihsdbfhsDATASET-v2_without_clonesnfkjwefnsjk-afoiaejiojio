//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY_SPOT '-'

int main()
{
    char board[BOARD_SIZE][BOARD_SIZE] = {
        {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
        {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
        {EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}
    };

    int player = PLAYER_X;
    int game_over = 0;
    int move_made = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Loop until the game is over
    while (!game_over)
    {
        // Get the move from the AI
        int move = rand() % 9;

        // If the move is valid, make it
        if (board[move / BOARD_SIZE][move % BOARD_SIZE] == EMPTY_SPOT)
        {
            board[move / BOARD_SIZE][move % BOARD_SIZE] = player;
            move_made = 1;
        }

        // Check if the game is over
        game_over = check_game_over(board, player);

        // If the move was not valid, try again
        if (!move_made)
        {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Print the board
        print_board(board);

        // Switch players
        player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    // Print the final board
    print_board(board);

    // Announce the winner
    if (game_over)
    {
        printf("Congratulations! The winner is: %c!\n", board[0][0] == PLAYER_X ? PLAYER_X : PLAYER_O);
    }
    else
    {
        printf("It's a draw!\n");
    }

    return 0;
}

int check_game_over(char **board, int player)
{
    // Check if the player has won
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        // Check if the player has won in a row
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
        {
            return 1;
        }

        // Check if the player has won in a column
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
        {
            return 1;
        }
    }

    // Check if the player has won in a diagonal
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return 1;
    }

    // If there are no winner, it's a draw
    return 0;
}

void print_board(char **board)
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%c ", board[i][j]);
        }

        printf("\n");
    }
}