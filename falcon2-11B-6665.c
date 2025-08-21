//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600
#define BALL_RADIUS 10
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 100
#define PADDLE_OFFSET 50
#define BALL_SPEED 2
#define MAX_BALL_SPEED 6
#define WALL_COLOR 0xFFFFFF
#define PADDLE_COLOR 0xFF0000
#define BALL_COLOR 0x00FF00

// Global variables
int ball_x = WIDTH/2 - BALL_RADIUS;
int ball_y = HEIGHT/2 - BALL_RADIUS;
int ball_dx = 0;
int ball_dy = 0;
int paddle_x = WIDTH - PADDLE_WIDTH - PADDLE_OFFSET;
int paddle_y = HEIGHT - PADDLE_HEIGHT - PADDLE_OFFSET;

// Function prototypes
void init_game();
void update_game();
void draw_game();

int main(int argc, char *argv[])
{
    // Initialize game
    init_game();

    // Game loop
    while(1)
    {
        // Update game
        update_game();

        // Draw game
        draw_game();

        // Check for exit condition
        if (getch() == 'q')
            break;
    }

    // Clean up resources
    return 0;
}

void init_game()
{
    // Clear screen
    system("cls");

    // Set random ball position and speed
    srand(time(NULL));
    ball_dx = rand() % (MAX_BALL_SPEED - BALL_SPEED) + BALL_SPEED;
    ball_dy = -rand() % (MAX_BALL_SPEED - BALL_SPEED) + BALL_SPEED;

    // Set paddle position
    paddle_x = WIDTH - PADDLE_WIDTH - PADDLE_OFFSET;
}

void update_game()
{
    // Update ball position
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check for collision with walls
    if (ball_x < 0 || ball_x > WIDTH || ball_y < 0 || ball_y > HEIGHT)
    {
        ball_dx *= -1;
        ball_dy *= -1;
    }

    // Check for collision with paddle
    if (ball_y <= (HEIGHT - PADDLE_HEIGHT - BALL_RADIUS) && ball_x <= (WIDTH - PADDLE_WIDTH - PADDLE_OFFSET))
    {
        ball_dx *= -1;
        ball_dy *= -1;
    }

    // Check for collision with ball
    if (ball_x <= (WIDTH - PADDLE_WIDTH - PADDLE_OFFSET) && ball_y <= (HEIGHT - PADDLE_HEIGHT - BALL_RADIUS))
    {
        ball_dx *= -1;
        ball_dy *= -1;
    }
}

void draw_game()
{
    // Clear screen
    system("cls");

    // Set background color
    printf("Background Color: 0x%02X%02X%02X\n", WALL_COLOR, WALL_COLOR, WALL_COLOR);

    // Set paddle color
    printf("Paddle Color: 0x%02X%02X%02X\n", PADDLE_COLOR, PADDLE_COLOR, PADDLE_COLOR);

    // Set ball color
    printf("Ball Color: 0x%02X%02X%02X\n", BALL_COLOR, BALL_COLOR, BALL_COLOR);

    // Set ball position
    printf("Ball Position: (%d, %d)\n", ball_x, ball_y);

    // Draw ball
    printf("Ball X: %d\n", ball_x);
    printf("Ball Y: %d\n", ball_y);

    // Draw paddle
    printf("Paddle X: %d\n", paddle_x);
    printf("Paddle Y: %d\n", paddle_y);

    // Draw game area
    printf("Game Area: (%d, %d)\n", WIDTH, HEIGHT);

    // Exit game
    printf("Exiting game...\n");
    return;
}