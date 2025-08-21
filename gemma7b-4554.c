//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

int main()
{
    // Initialize variables
    int x = LEFT_BOUND, y = 0, direction = 1, speed = 1;
    char board[10][50] = {{0}};

    // Draw the initial board
    board[y][x] = 'O';
    drawBoard(board);

    // Game loop
    while (!board[y][x] || x < RIGHT_BOUND)
    {
        // Move the invader
        x += direction * speed;

        // Draw the updated board
        board[y][x] = 'O';
        drawBoard(board);

        // Check if the invader has reached the right or left boundary
        if (x == RIGHT_BOUND || x == LEFT_BOUND)
        {
            direction *= -1;
        }

        // Pause
        sleep(1);
    }

    // Game over
    printf("Game over!\n");

    return 0;
}

void drawBoard(char board[10][50])
{
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 50; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}