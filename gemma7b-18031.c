//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 5

#define UP_BOUND 0
#define DOWN_BOUND 3

#define BULLET_SPEED 2

int main()
{
    // Initialize game variables
    int x = RIGHT_BOUND;
    int y = DOWN_BOUND;
    int direction = 1;
    int bullets[5] = {0, 0, 0, 0, 0};

    // Game loop
    while (1)
    {
        // Draw the game screen
        draw_screen(x, y, bullets);

        // Move the invader
        x += direction * BULLET_SPEED;

        // Check if the invader has reached the bounds
        if (x < LEFT_BOUND || x > RIGHT_BOUND)
        {
            direction *= -1;
        }

        // Check if the invader has been shot
        if (bullets[x] == 1)
        {
            // Reset the invader's position
            x = RIGHT_BOUND;
            y = DOWN_BOUND;

            // Reset the bullets
            for (int i = 0; i < 5; i++)
            {
                bullets[i] = 0;
            }
        }

        // Handle user input
        int input = get_input();

        // Check if the user has quit the game
        if (input == 2)
        {
            break;
        }

        // Fire a bullet
        if (input == 1)
        {
            bullets[x] = 1;
        }
    }

    // End the game
    end_game();

    return 0;
}

void draw_screen(int x, int y, int bullets[])
{
    // Draw the border
    draw_border();

    // Draw the invader
    draw_invader(x, y);

    // Draw the bullets
    draw_bullets(bullets);

    // Display the score
    display_score();
}

int get_input()
{
    // Get the user's input
    int input = getchar();

    // Return the input
    return input;
}

void end_game()
{
    // Display the game over message
    printf("Game over!\n");

    // Pause the game
    pause();
}

void draw_border()
{
    // Draw the top border
    printf("_____________________\n");

    // Draw the left border
    printf("|");

    // Draw the invader's path
    for (int i = 0; i < RIGHT_BOUND; i++)
    {
        printf("==");
    }

    // Draw the right border
    printf("|\n");
}

void draw_invader(int x, int y)
{
    // Draw the invader
    printf("O ");

    // Move the invader
    for (int i = 0; i < x; i++)
    {
        printf(" ");
    }
}

void draw_bullets(int bullets[])
{
    // Draw the bullets
    for (int i = 0; i < 5; i++)
    {
        if (bullets[i] == 1)
        {
            printf("* ");
        }
    }
}

void display_score()
{
    // Display the score
    printf("Score: 0\n");
}

void pause()
{
    // Pause the game
    printf("Press any key to continue...");
    getchar();
}