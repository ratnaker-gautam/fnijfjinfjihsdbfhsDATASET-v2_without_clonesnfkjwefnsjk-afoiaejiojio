//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Declare and initialize variables
    int board[8][8];
    int player_one_turn = 1;
    int player_two_turn = 2;
    int current_player = player_one_turn;
    int row, col;
    char input[100];

    // Initialize the board with empty spaces
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            board[i][j] = 0;
        }
    }

    // Define the move rules
    int moves[] = { -1, 0, 1, 0, -1, 1, -1, -1 };
    int moves_size = sizeof(moves) / sizeof(moves[0]);

    // Define the function to check if a move is valid
    int is_valid_move(int row, int col)
    {
        int i;
        for (i = 0; i < moves_size; i++)
        {
            int new_row = row + moves[i];
            int new_col = col + moves[i + moves_size];

            if (new_row < 0 || new_row > 7 || new_col < 0 || new_col > 7)
            {
                return 0;
            }
        }

        return 1;
    }

    // Define the function to make a move
    int make_move(int row, int col)
    {
        int i;
        for (i = 0; i < moves_size; i++)
        {
            int new_row = row + moves[i];
            int new_col = col + moves[i + moves_size];

            if (is_valid_move(new_row, new_col))
            {
                board[new_row][new_col] = current_player;
                return 1;
            }
        }

        return 0;
    }

    // Define the function to check if a player has won
    int has_won(int player)
    {
        int i;
        for (i = 0; i < 8; i++)
        {
            if (board[i][0] == player && board[i][7] == player)
            {
                return 1;
            }
            if (board[0][i] == player && board[7][i] == player)
            {
                return 1;
            }
            if (board[0][0] == player && board[7][7] == player)
            {
                return 1;
            }
            if (board[0][7] == player && board[7][0] == player)
            {
                return 1;
            }
        }

        return 0;
    }

    // Define the function to check if the game is over
    int is_game_over()
    {
        int i;
        for (i = 0; i < 8; i++)
        {
            if (board[i][0]!= 0 && board[i][0]!= player_one_turn && board[i][0]!= player_two_turn)
            {
                return 0;
            }
            if (board[0][i]!= 0 && board[0][i]!= player_one_turn && board[0][i]!= player_two_turn)
            {
                return 0;
            }
            if (board[7][i]!= 0 && board[7][i]!= player_one_turn && board[7][i]!= player_two_turn)
            {
                return 0;
            }
            if (board[0][7]!= 0 && board[0][7]!= player_one_turn && board[0][7]!= player_two_turn)
            {
                return 0;
            }
        }

        for (i = 0; i < 8; i++)
        {
            if (board[i][0] == player_one_turn && board[i][7] == player_one_turn)
            {
                return 1;
            }
            if (board[i][0] == player_two_turn && board[i][7] == player_two_turn)
            {
                return 1;
            }
        }

        return 0;
    }

    // Main game loop
    while (!is_game_over())
    {
        // Print the current board
        printf(" 0 1 2 3 4 5 6 7\n");
        for (int i = 0; i < 8; i++)
        {
            for (int j = 0; j < 8; j++)
            {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Ask for a move
        printf("Player %d, enter your move (row, col): ", current_player);
        fgets(input, 100, stdin);

        // Parse the input
        char* tokens[2];
        char* token = strtok(input, " ");
        int row = atoi(token);
        token = strtok(NULL, " ");
        int col = atoi(token);

        // Make the move
        if (make_move(row, col))
        {
            current_player = 1 - current_player;
            if (has_won(current_player))
            {
                printf("Player %d wins!\n", current_player);
                break;
            }
        }

        // Switch turns
        if (current_player == player_one_turn)
        {
            current_player = player_two_turn;
        }
        else
        {
            current_player = player_one_turn;
        }
    }

    // End of the game
    if (is_game_over())
    {
        printf("Game ended in a draw\n");
    }

    return 0;
}