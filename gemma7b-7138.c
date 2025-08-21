//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Define the number of rows and columns in the grid
#define ROWS 5
#define COLS 10

// Define the direction of the invader
#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3

// Define the invader's speed
#define SPEED 5

// Define the invader's starting position
#define START_ROW 0
#define START_COL 0

// Define the invader's movement pattern
#define PATTERN_SIZE 5
#define PATTERN_DELAY 200

// Define the game over flag
#define GAME_OVER 0

// Declare the game state variables
int invader_row, invader_col, invader_dir, invader_speed, game_over;

// Function to initialize the game state
void initialize_game()
{
    invader_row = START_ROW;
    invader_col = START_COL;
    invader_dir = UP;
    invader_speed = SPEED;
    game_over = GAME_OVER;
}

// Function to move the invader
void move_invader()
{
    switch (invader_dir)
    {
        case UP:
            invader_row--;
            break;
        case DOWN:
            invader_row++;
            break;
        case LEFT:
            invader_col--;
            break;
        case RIGHT:
            invader_col++;
            break;
    }

    // If the invader reaches the edge of the grid, change direction
    if (invader_row < 0 || invader_row >= ROWS)
    {
        invader_dir = (invader_dir == UP) ? DOWN : UP;
    }

    // If the invader reaches the edge of the column, change direction
    if (invader_col < 0 || invader_col >= COLS)
    {
        invader_dir = (invader_dir == LEFT) ? RIGHT : LEFT;
    }
}

// Function to draw the grid
void draw_grid()
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (invader_row == r && invader_col == c)
            {
                printf("O ");
            }
            else
            {
                printf(". ");
            }
        }

        printf("\n");
    }
}

// Function to check if the game is over
int check_game_over()
{
    // If the invader reaches the bottom of the grid, the game is over
    if (invader_row >= ROWS - 1)
    {
        return 1;
    }

    // If the invader reaches the right side of the grid, the game is over
    if (invader_col >= COLS - 1)
    {
        return 1;
    }

    // If the invader reaches the left side of the grid, the game is over
    if (invader_col <= 0)
    {
        return 1;
    }

    return 0;
}

int main()
{
    initialize_game();

    // Game loop
    while (!check_game_over())
    {
        move_invader();
        draw_grid();

        // Delay for the invader's movement
        sleep(PATTERN_DELAY);
    }

    // Game over message
    printf("Game Over!\n");

    return 0;
}