//Gemma-7B DATASET v1.0 Category: Math exercise ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n;
    printf("Enter the number of players: ");
    scanf("%d", &n);

    int player_array[n];
    for(int i = 0; i < n; i++)
    {
        printf("Enter the name of player %d: ", i + 1);
        scanf("%s", player_array[i]);
    }

    int game_board[n][n];
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            game_board[i][j] = 0;
        }
    }

    int turn = 0;
    while(1)
    {
        int row, column;
        printf("Enter the row and column of your move (e.g. 1 2): ");
        scanf("%d %d", &row, &column);

        if(game_board[row][column] != 0)
        {
            printf("That move is already made.\n");
            continue;
        }

        game_board[row][column] = player_array[turn];
        turn++;

        int winner = check_winner(game_board, player_array, n);
        if(winner != -1)
        {
            printf("%s won the game!\n", player_array[winner]);
            break;
        }

        if(turn == n * n - 1)
        {
            printf("It's a draw.\n");
            break;
        }
    }

    return 0;
}

int check_winner(int **game_board, int *player_array, int n)
{
    for(int i = 0; i < n; i++)
    {
        // Check rows
        for(int j = 0; j < n; j++)
        {
            if(game_board[i][j] == player_array[0] && game_board[i][j] == player_array[1] && game_board[i][j] == player_array[2])
            {
                return 0;
            }
        }

        // Check columns
        for(int j = 0; j < n; j++)
        {
            if(game_board[j][0] == player_array[0] && game_board[j][0] == player_array[1] && game_board[j][0] == player_array[2])
            {
                return 0;
            }
        }

        // Check diagonals
        if(game_board[0][0] == player_array[0] && game_board[1][1] == player_array[1] && game_board[2][2] == player_array[2])
        {
            return 0;
        }

        if(game_board[0][2] == player_array[0] && game_board[1][1] == player_array[1] && game_board[2][0] == player_array[2])
        {
            return 0;
        }
    }

    return -1;
}