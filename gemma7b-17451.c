//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY 0
#define PLAYER_X 1
#define PLAYER_O 2

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY, EMPTY, EMPTY},
                                {EMPTY, EMPTY, EMPTY},
                                {EMPTY, EMPTY, EMPTY}};

    int player = PLAYER_X;
    int game_state = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Play the game until someone wins or it's a draw
    while (game_state == 0)
    {
        // Get the player's move
        int move_x = rand() % BOARD_SIZE;
        int move_y = rand() % BOARD_SIZE;

        // If the move is valid, make the move
        if (board[move_x][move_y] == EMPTY)
        {
            board[move_x][move_y] = player;
            player = (player == PLAYER_X) ? PLAYER_O : PLAYER_X;
        }

        // Check if the player has won or if it's a draw
        game_state = check_game_state(board, player);
    }

    // Print the game board
    print_board(board);

    // Print the winner or draw message
    if (game_state == PLAYER_X)
    {
        printf("Player X won!\n");
    }
    else if (game_state == PLAYER_O)
    {
        printf("Player O won!\n");
    }
    else
    {
        printf("It's a draw!\n");
    }

    return 0;
}

int check_game_state(int **board, int player)
{
    // Check if the player has won
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        // Check if the player has won in a row
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == player && board[i][j] == board[i][j+1] && board[i][j] == board[i][j+2])
            {
                return player;
            }
        }

        // Check if the player has won in a column
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (board[j][0] == player && board[j][1] == board[j][2] && board[j][0] == board[j][2])
            {
                return player;
            }
        }

        // Check if the player has won in a diagonal
        if (board[0][0] == player && board[1][1] == board[2][2] && board[0][0] == board[2][2])
        {
            return player;
        }
    }

    // If there has not been a winner, it's a draw
    return 0;
}

void print_board(int **board)
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board[i][j]);
        }

        printf("\n");
    }
}