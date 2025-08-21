//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

int main()
{
    int x = 0, y = 0, direction = RIGHT, speed = 1, invader_x = 0, invader_y = 0;
    char board[10][10] = {{0}};

    // Draw the initial board
    draw_board(board);

    // Game loop
    while (!board[invader_y][invader_x] && direction != LEFT)
    {
        // Move the invader
        move_invader(board, invader_x, invader_y, direction);

        // Draw the updated board
        draw_board(board);

        // Check if the invader has reached the edge of the board
        if (board[invader_y][invader_x] == '#')
        {
            direction = LEFT;
        }

        // Pause the game
        sleep(speed);
    }

    // Game over
    draw_board(board);
    printf("Game over!");

    return 0;
}

void draw_board(char **board)
{
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void move_invader(char **board, int x, int y, int direction)
{
    switch (direction)
    {
        case RIGHT:
            board[y][x] = 'O';
            board[y][x + 1] = '#';
            x++;
            break;
        case LEFT:
            board[y][x] = 'O';
            board[y][x - 1] = '#';
            x--;
            break;
        case UP:
            board[y][x] = 'O';
            board[y - 1][x] = '#';
            y--;
            break;
        case DOWN:
            board[y][x] = 'O';
            board[y + 1][x] = '#';
            y++;
            break;
    }
    board[y][x] = 'O';
}