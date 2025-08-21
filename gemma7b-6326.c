//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2
#define PADDLE_SIZE 4

int main()
{
    char board[BOARD_SIZE][BOARD_SIZE] = {{'-', '-', '-', '-', '-', '-'},
                              {'-', 'O', 'O', '-', '-', '-'},
                              {'-', 'O', 'O', 'O', '-', '-'},
                              {'-', 'O', 'O', 'O', 'O', '-'},
                              {'-', '-', '-', '-', '-', '-'}};

    int ball_x = 2;
    int ball_y = 1;
    int paddle_x = 0;
    int paddle_y = BOARD_SIZE - 1;

    char direction = 'r';

    while (1)
    {
        switch (direction)
        {
            case 'r':
                ball_x++;
                break;
            case 'l':
                ball_x--;
                break;
            case 'u':
                ball_y--;
                break;
            case 'd':
                ball_y++;
                break;
        }

        if (ball_x >= BOARD_SIZE - BALL_SIZE || ball_x < 0)
        {
            direction = 'l';
        }

        if (ball_y >= BOARD_SIZE - PADDLE_SIZE || ball_y < 0)
        {
            direction = 'u';
        }

        if (board[ball_y][ball_x] == 'O' && board[paddle_y][paddle_x] == 'O')
        {
            printf("Game over!\n");
            break;
        }

        board[ball_y][ball_x] = 'O';
        board[paddle_y][paddle_x] = 'O';

        print_board(board);

        sleep(0.1);
    }

    return 0;
}

void print_board(char board[][BOARD_SIZE])
{
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            printf("%c ", board[y][x]);
        }

        printf("\n");
    }
}