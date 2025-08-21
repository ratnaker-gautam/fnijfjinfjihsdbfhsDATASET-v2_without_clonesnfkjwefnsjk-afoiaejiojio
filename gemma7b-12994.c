//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: single-threaded
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BOARD_SIZE 5

int main()
{
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0}};

    int player_x = 0;
    int player_y = 0;
    int ball_x = 2;
    int ball_y = 2;
    int direction = 1;

    time_t t = time(NULL);
    int score = 0;

    while (!board[ball_y][ball_x] && time(NULL) - t < 60)
    {
        switch (direction)
        {
            case 1:
                ball_y--;
                break;
            case 2:
                ball_x++;
                break;
            case 3:
                ball_y++;
                break;
            case 4:
                ball_x--;
                break;
        }

        board[ball_y][ball_x] = 1;

        if (ball_x == player_x && ball_y == player_y)
        {
            score++;
            board[player_y][player_x] = 2;
            direction = rand() % 4 + 1;
            player_x = ball_x;
            player_y = ball_y;
        }

        system("clear");
        draw_board(board, player_x, player_y, ball_x, ball_y);
        printf("Score: %d\n", score);
        sleep(0.1);
    }

    system("clear");
    draw_board(board, player_x, player_y, ball_x, ball_y);
    printf("Game Over! Your score: %d\n", score);

    return 0;
}

void draw_board(int **board, int player_x, int player_y, int ball_x, int ball_y)
{
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            if (x == ball_x && y == ball_y)
            {
                printf("O ");
            }
            else if (x == player_x && y == player_y)
            {
                printf("P ");
            }
            else
            {
                printf(". ");
            }
        }

        printf("\n");
    }
}