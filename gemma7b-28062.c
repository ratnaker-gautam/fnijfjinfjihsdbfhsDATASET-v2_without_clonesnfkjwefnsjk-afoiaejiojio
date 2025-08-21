//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

int main()
{
    int board[WIDTH][HEIGHT] = {{0, 1, 1, 0, 0},
                              {0, 1, 1, 1, 0},
                              {0, 0, 0, 1, 0},
                              {0, 0, 0, 0, 1},
                              {0, 0, 0, 0, 0}};

    int player_x = 0;
    int player_y = 0;

    char direction = ' ';

    while (1)
    {
        system("clear");
        draw_board(board, player_x, player_y);

        switch (direction)
        {
            case 'w':
                if (player_y > 0 && board[player_x][player_y - 1] == 0)
                {
                    player_y--;
                }
                break;
            case 'a':
                if (player_x > 0 && board[player_x - 1][player_y] == 0)
                {
                    player_x--;
                }
                break;
            case 's':
                if (player_y < HEIGHT - 1 && board[player_x][player_y + 1] == 0)
                {
                    player_y++;
                }
                break;
            case 'd':
                if (player_x < WIDTH - 1 && board[player_x + 1][player_y] == 0)
                {
                    player_x++;
                }
                break;
            default:
                break;
        }

        if (board[player_x][player_y] == 2)
        {
            printf("You win!");
            break;
        }
    }

    return 0;
}

void draw_board(int **board, int player_x, int player_y)
{
    for (int y = 0; y < HEIGHT; y++)
    {
        for (int x = 0; x < WIDTH; x++)
        {
            if (x == player_x && y == player_y)
            {
                printf("O ");
            }
            else if (board[x][y] == 1)
            {
                printf("X ");
            }
            else
            {
                printf(". ");
            }
        }

        printf("\n");
    }
}