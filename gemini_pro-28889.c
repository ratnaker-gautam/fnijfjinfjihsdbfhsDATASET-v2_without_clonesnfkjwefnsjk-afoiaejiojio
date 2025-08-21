//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

// Screen dimensions
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25

// Paddle dimensions
#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 3

// Ball dimensions
#define BALL_WIDTH 1
#define BALL_HEIGHT 1

// Player positions
#define PLAYER_1_X 0
#define PLAYER_1_Y (SCREEN_HEIGHT / 2) - (PADDLE_HEIGHT / 2)
#define PLAYER_2_X SCREEN_WIDTH - PADDLE_WIDTH
#define PLAYER_2_Y (SCREEN_HEIGHT / 2) - (PADDLE_HEIGHT / 2)

// Ball position
#define BALL_X (SCREEN_WIDTH / 2) - (BALL_WIDTH / 2)
#define BALL_Y (SCREEN_HEIGHT / 2) - (BALL_HEIGHT / 2)

// Ball speed
#define BALL_X_SPEED 1
#define BALL_Y_SPEED 1

// Player speed
#define PLAYER_SPEED 1

// Game state
#define GAME_STATE_RUNNING 0
#define GAME_STATE_OVER 1

// Function prototypes
void draw_screen();
void update_ball();
void update_players();
void check_collisions();
int get_player_input();

// Global variables
int game_state = GAME_STATE_RUNNING;
int player_1_score = 0;
int player_2_score = 0;
int ball_x = BALL_X;
int ball_y = BALL_Y;
int ball_x_speed = BALL_X_SPEED;
int ball_y_speed = BALL_Y_SPEED;
int player_1_y = PLAYER_1_Y;
int player_2_y = PLAYER_2_Y;

int main()
{
    // Initialize the screen
    draw_screen();

    // Game loop
    while (game_state == GAME_STATE_RUNNING)
    {
        // Update the ball
        update_ball();

        // Update the players
        update_players();

        // Check for collisions
        check_collisions();

        // Draw the screen
        draw_screen();
    }

    // Game over
    printf("Game over!\n");
    printf("Player 1 score: %d\n", player_1_score);
    printf("Player 2 score: %d\n", player_2_score);

    return 0;
}

void draw_screen()
{
    // Clear the screen
    system("clear");

    // Draw the top and bottom borders
    for (int i = 0; i < SCREEN_WIDTH; i++)
    {
        printf("#");
    }
    printf("\n");

    // Draw the left and right borders
    for (int i = 0; i < SCREEN_HEIGHT; i++)
    {
        printf("#");
        for (int j = 0; j < SCREEN_WIDTH - 2; j++)
        {
            printf(" ");
        }
        printf("#\n");
    }

    // Draw the top and bottom borders
    for (int i = 0; i < SCREEN_WIDTH; i++)
    {
        printf("#");
    }
    printf("\n");

    // Draw the ball
    for (int i = 0; i < BALL_HEIGHT; i++)
    {
        for (int j = 0; j < BALL_WIDTH; j++)
        {
            printf("O");
        }
        printf("\n");
    }

    // Draw the players
    for (int i = 0; i < PADDLE_HEIGHT; i++)
    {
        for (int j = 0; j < PADDLE_WIDTH; j++)
        {
            printf("|");
        }
        printf("\n");
    }

    // Draw the scores
    printf("Player 1: %d\n", player_1_score);
    printf("Player 2: %d\n", player_2_score);
}

void update_ball()
{
    // Update the ball's position
    ball_x += ball_x_speed;
    ball_y += ball_y_speed;

    // Check if the ball has hit the left or right wall
    if (ball_x < 0 || ball_x > SCREEN_WIDTH - BALL_WIDTH)
    {
        ball_x_speed = -ball_x_speed;
    }

    // Check if the ball has hit the top or bottom wall
    if (ball_y < 0 || ball_y > SCREEN_HEIGHT - BALL_HEIGHT)
    {
        ball_y_speed = -ball_y_speed;
    }
}

void update_players()
{
    // Get the player input
    int player_1_input = get_player_input();
    int player_2_input = get_player_input();

    // Update the player's positions
    player_1_y += player_1_input * PLAYER_SPEED;
    player_2_y += player_2_input * PLAYER_SPEED;

    // Check if the players have hit the top or bottom wall
    if (player_1_y < 0)
    {
        player_1_y = 0;
    }
    else if (player_1_y > SCREEN_HEIGHT - PADDLE_HEIGHT)
    {
        player_1_y = SCREEN_HEIGHT - PADDLE_HEIGHT;
    }

    if (player_2_y < 0)
    {
        player_2_y = 0;
    }
    else if (player_2_y > SCREEN_HEIGHT - PADDLE_HEIGHT)
    {
        player_2_y = SCREEN_HEIGHT - PADDLE_HEIGHT;
    }
}

void check_collisions()
{
    // Check if the ball has hit the player 1's paddle
    if (ball_x <= PLAYER_1_X + PADDLE_WIDTH && ball_y >= player_1_y && ball_y <= player_1_y + PADDLE_HEIGHT)
    {
        ball_x_speed = -ball_x_speed;
    }

    // Check if the ball has hit the player 2's paddle
    if (ball_x >= PLAYER_2_X && ball_y >= player_2_y && ball_y <= player_2_y + PADDLE_HEIGHT)
    {
        ball_x_speed = -ball_x_speed;
    }

    // Check if the ball has hit the top or bottom wall
    if (ball_y < 0 || ball_y > SCREEN_HEIGHT - BALL_HEIGHT)
    {
        ball_y_speed = -ball_y_speed;
    }

    // Check if the ball has hit the left or right wall
    if (ball_x < 0 || ball_x > SCREEN_WIDTH - BALL_WIDTH)
    {
        // Reset the ball's position
        ball_x = BALL_X;
        ball_y = BALL_Y;

        // Reset the ball's speed
        ball_x_speed = BALL_X_SPEED;
        ball_y_speed = BALL_Y_SPEED;

        // Increment the player's score
        if (ball_x < 0)
        {
            player_2_score++;
        }
        else
        {
            player_1_score++;
        }
    }
}

int get_player_input()
{
    // Get the player's input
    int input = getchar();

    // Convert the input to an integer
    input -= '0';

    // Return the input
    return input;
}