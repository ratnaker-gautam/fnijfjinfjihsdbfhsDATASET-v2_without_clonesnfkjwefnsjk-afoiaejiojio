//Gemma-7B DATASET v1.0 Category: Table Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM 10

int main()
{
    int board[MAX_NUM][MAX_NUM] = {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    int player1_pos_x = 0;
    int player1_pos_y = 0;

    int player2_pos_x = MAX_NUM - 1;
    int player2_pos_y = MAX_NUM - 1;

    int direction = 1;

    while (board[player1_pos_x][player1_pos_y] != board[player2_pos_x][player2_pos_y])
    {
        switch (direction)
        {
            case 1:
                player1_pos_x++;
                break;
            case 2:
                player1_pos_y--;
                break;
            case 3:
                player1_pos_x--;
                break;
            case 4:
                player1_pos_y++;
                break;
        }

        if (board[player1_pos_x][player1_pos_y] == 1)
        {
            direction = (direction + 1) % 4;
        }

        board[player1_pos_x][player1_pos_y] = 1;
    }

    printf("Game Over!\n");

    return 0;
}