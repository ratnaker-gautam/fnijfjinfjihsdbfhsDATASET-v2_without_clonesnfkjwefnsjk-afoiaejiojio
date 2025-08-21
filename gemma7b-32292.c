//Gemma-7B DATASET v1.0 Category: Table Game ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int num_players = 2;
    int game_board[6][6] = {{0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0}};

    make_move(num_players, game_board);

    return 0;
}

void make_move(int num_players, int game_board[][6])
{
    int move_row, move_col;

    printf("Enter your move (row, column): ");
    scanf("%d %d", &move_row, &move_col);

    if (valid_move(move_row, move_col, num_players, game_board))
    {
        game_board[move_row][move_col] = num_players;
        make_move(num_players, game_board);
    }
    else
    {
        printf("Invalid move. Please try again.\n");
        make_move(num_players, game_board);
    }
}

int valid_move(int move_row, int move_col, int num_players, int game_board[][6])
{
    if (move_row < 0 || move_row >= 6)
    {
        return 0;
    }
    if (move_col < 0 || move_col >= 6)
    {
        return 0;
    }
    if (game_board[move_row][move_col] != 0)
    {
        return 0;
    }

    return 1;
}