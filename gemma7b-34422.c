//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 21
#define WIDTH 40

int main()
{
    int x, y, ai_x, ai_y, score_player = 0, score_ai = 0;
    char board[HEIGHT][WIDTH] = {{0}};

    // Initialize the board
    for(x = 0; x < WIDTH; x++)
    {
        for(y = 0; y < HEIGHT; y++)
        {
            board[y][x] = '-';
        }
    }

    // Place the paddles
    board[1][0] = 'P';
    board[1][WIDTH - 1] = 'P';

    // Seed the random number generator
    srand(time(NULL));

    // AI movement parameters
    ai_x = rand() % WIDTH;
    ai_y = 0;

    // Game loop
    while(score_player < 5 && score_ai < 5)
    {
        // Player's turn
        printf("Enter your move (x, y): ");
        scanf("%d %d", &x, &y);

        // Validate the move
        if(x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Place the ball
        board[y][x] = 'B';

        // AI's turn
        ai_y++;
        if(board[ai_y][ai_x] == '-')
        {
            board[ai_y][ai_x] = 'B';
        }
        else
        {
            ai_y--;
        }

        // Check if the ball has reached the paddle
        if(board[ai_y][ai_x] == 'B' && board[ai_y][ai_x] == board[1][0] || board[ai_y][ai_x] == 'B' && board[ai_y][ai_x] == board[1][WIDTH - 1])
        {
            score_ai++;
            board[ai_y][ai_x] = 'A';
        }

        // Print the board
        for(x = 0; x < WIDTH; x++)
        {
            for(y = 0; y < HEIGHT; y++)
            {
                printf("%c ", board[y][x]);
            }
            printf("\n");
        }

        // Check if the player has won
        if(board[1][x] == 'B')
        {
            score_player++;
            board[1][x] = 'W';
        }
    }

    // Game over
    printf("Game over! Final score: %d - %d", score_player, score_ai);

    return 0;
}