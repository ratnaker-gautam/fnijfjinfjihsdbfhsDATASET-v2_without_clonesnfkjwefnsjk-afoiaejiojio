//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 11

int main()
{
    // Initialize variables
    int board[BOARD_SIZE] = {0};
    int player_pos = 0;
    int ai_pos = BOARD_SIZE - 1;
    int ball_pos = BOARD_SIZE / 2;
    int ball_dir = 1;
    int score_player = 0;
    int score_ai = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (score_player < 5 && score_ai < 5)
    {
        // Draw the board
        for (int i = 0; i < BOARD_SIZE; i++)
        {
            printf("%c ", board[i]);
        }

        // Move the ball
        ball_pos += ball_dir;

        // Check if the ball has reached the boundaries
        if (ball_pos == 0 || ball_pos == BOARD_SIZE - 1)
        {
            ball_dir *= -1;
        }

        // Move the AI paddle
        if (board[ai_pos] == 0)
        {
            ai_pos = rand() % BOARD_SIZE;
        }

        // Check if the ball has hit the AI paddle
        if (board[ai_pos] == 1 && ball_pos == ai_pos)
        {
            ball_dir *= -1;
            score_ai++;
        }

        // Check if the ball has hit the player paddle
        if (board[player_pos] == 1 && ball_pos == player_pos)
        {
            ball_dir *= -1;
            score_player++;
        }

        // Update the board
        board[ball_pos] = 1;
        board[player_pos] = 1;
        board[ai_pos] = 1;

        // Pause the game
        printf("\nPress any key to continue...");
        getchar();

        // Clear the board
        for (int i = 0; i < BOARD_SIZE; i++)
        {
            board[i] = 0;
        }
    }

    // Game over
    printf("Game over!\n");
    printf("Score: %d - %d", score_player, score_ai);

    return 0;
}