//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SIZE 10
#define BALL_SIZE 10
#define COURT_WIDTH 50
#define COURT_HEIGHT 20

#define PADDLE_SPEED 5
#define BALL_SPEED 3

// Player 1's paddle
int paddle1_x = 0;
int paddle1_y = COURT_HEIGHT / 2 - MAX_PADDLE_SIZE / 2;

// Player 2's paddle
int paddle2_x = COURT_WIDTH - MAX_PADDLE_SIZE - 1;
int paddle2_y = COURT_HEIGHT / 2 - MAX_PADDLE_SIZE / 2;

// Ball's position
int ball_x = COURT_WIDTH / 2;
int ball_y = COURT_HEIGHT / 2;

// Ball's direction
int ball_dx = BALL_SPEED;
int ball_dy = BALL_SPEED;

// AI opponent's movement
int ai_paddle_y = COURT_HEIGHT / 2 - MAX_PADDLE_SIZE / 2;

// Game loop
int main()
{
    // Initialize the clock
    srand(time(NULL));

    // Game loop
    while (1)
    {
        // Display the court
        system("clear");
        draw_court();

        // Move the ball
        move_ball();

        // Check if the ball has hit a paddle
        if (check_collision())
        {
            // Bounce the ball off the paddle
            bounce_ball();
        }

        // Move the AI paddle
        ai_move();

        // Check if the ball has reached the edge of the court
        if (ball_x < 0 || ball_x >= COURT_WIDTH)
        {
            // Game over
            break;
        }

        // Sleep for a bit
        sleep(0.05);
    }

    // Print the game over message
    printf("Game over!");

    return 0;
}

// Draw the court
void draw_court()
{
    int i, j;

    // Draw the top and bottom walls
    for (i = 0; i < COURT_WIDTH; i++)
    {
        for (j = 0; j < 2; j++)
        {
            printf("%c", '-');
        }
        printf("\n");
    }

    // Draw the left and right walls
    for (j = 0; j < COURT_HEIGHT; j++)
    {
        for (i = 0; i < 2; i++)
        {
            printf("%c", '-');
        }
        printf("\n");
    }

    // Draw the paddles
    printf("  |");
    for (i = paddle1_x; i < paddle1_x + MAX_PADDLE_SIZE; i++)
    {
        printf("%c ", '*');
    }
    printf("|\n");

    printf("  |");
    for (i = paddle2_x; i < paddle2_x + MAX_PADDLE_SIZE; i++)
    {
        printf("%c ", '*');
    }
    printf("|\n");

    // Draw the ball
    printf("  |%c|", '*');
    printf("\n");
}

// Move the ball
void move_ball()
{
    ball_x += ball_dx * 0.05;
    ball_y += ball_dy * 0.05;
}

// Check if the ball has hit a paddle
int check_collision()
{
    if (ball_x >= paddle1_x && ball_x <= paddle1_x + MAX_PADDLE_SIZE && ball_y >= paddle1_y && ball_y <= paddle1_y + MAX_PADDLE_SIZE)
    {
        return 1;
    }

    if (ball_x >= paddle2_x && ball_x <= paddle2_x + MAX_PADDLE_SIZE && ball_y >= paddle2_y && ball_y <= paddle2_y + MAX_PADDLE_SIZE)
    {
        return 1;
    }

    return 0;
}

// Bounce the ball off the paddle
void bounce_ball()
{
    ball_dy *= -1;
}

// Move the AI paddle
void ai_move()
{
    if (ball_y > ai_paddle_y)
    {
        ai_paddle_y++;
    }

    if (ball_y < ai_paddle_y)
    {
        ai_paddle_y--;
    }
}