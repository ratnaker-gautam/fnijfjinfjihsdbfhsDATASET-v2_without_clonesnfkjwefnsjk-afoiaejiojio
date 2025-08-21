//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 5
#define HEIGHT 5

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

char board[WIDTH][HEIGHT] = {{' ', ' ', ' ', ' ', ' '},
 {' ', ' ', ' ', ' ', ' '},
 {' ', 'O', 'O', ' ', ' '},
 {' ', ' ', ' ', 'O', ' '},
 {' ', ' ', ' ', ' ', ' '}};

int main()
{

    int x = 2;
    int y = 2;
    int direction = RIGHT;

    // Game Loop
    while (!board[x][y] && direction)
    {
        switch (direction)
        {
            case LEFT:
                board[x][y] = 'O';
                x--;
                break;
            case RIGHT:
                board[x][y] = 'O';
                x++;
                break;
            case UP:
                board[x][y] = 'O';
                y--;
                break;
            case DOWN:
                board[x][y] = 'O';
                y++;
                break;
        }

        // Check if the move is valid
        if (board[x][y] == 'O' || board[x][y] == '#')
        {
            direction = 0;
        }
    }

    // Print the board
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%c ", board[j][i]);
        }
        printf("\n");
    }

    return 0;
}