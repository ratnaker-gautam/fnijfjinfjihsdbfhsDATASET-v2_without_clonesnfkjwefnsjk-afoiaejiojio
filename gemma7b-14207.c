//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SIZE 10
#define PADDLE_SPEED 5
#define BALL_SPEED 3
#define COURT_WIDTH 80
#define COURT_HEIGHT 20

int main()
{
    int score1 = 0, score2 = 0;
    char key, direction, ball_direction;
    int ball_x = COURT_WIDTH / 2, ball_y = COURT_HEIGHT - 1;
    int paddle1_x = 0, paddle1_y = COURT_HEIGHT - MAX_PADDLE_SIZE - 1;
    int paddle2_x = COURT_WIDTH - MAX_PADDLE_SIZE - 1, paddle2_y = 0;
    srand(time(NULL));

    while (score1 < 11 && score2 < 11)
    {
        // Display the court
        system("clear");
        for (int y = 0; y < COURT_HEIGHT; y++)
        {
            for (int x = 0; x < COURT_WIDTH; x++)
            {
                if (x == ball_x && y == ball_y)
                    printf("O ");
                else if (x == paddle1_x && y == paddle1_y)
                    printf("P ");
                else if (x == paddle2_x && y == paddle2_y)
                    printf("P ");
                else
                    printf(" ");
            }
            printf("\n");
        }

        // Get the user input
        key = getchar();

        // Move the paddle
        switch (key)
        {
            case 'w':
                paddle1_y--;
                break;
            case 's':
                paddle1_y++;
                break;
        }

        // Move the ball
        switch (ball_direction)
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

        // Check if the ball has hit a paddle
        if (ball_x == paddle1_x && ball_y == paddle1_y)
        {
            ball_direction = 'r';
            score2++;
        }
        else if (ball_x == paddle2_x && ball_y == paddle2_y)
        {
            ball_direction = 'l';
            score1++;
        }

        // Check if the ball has hit the wall
        if (ball_x < 0 || ball_x >= COURT_WIDTH)
        {
            ball_direction = 'u';
        }
        if (ball_y < 0)
        {
            ball_direction = 'd';
        }
    }

    // Display the final score
    system("clear");
    printf("Game Over!\n");
    printf("Score: %d - %d", score1, score2);
    return 0;
}