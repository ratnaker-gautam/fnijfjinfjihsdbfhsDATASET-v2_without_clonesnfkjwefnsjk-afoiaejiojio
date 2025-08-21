//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 21

typedef struct Paddle
{
    int x, y, speed, direction;
} Paddle;

void initialize_paddles(Paddle *p1, Paddle *p2)
{
    p1->x = BOARD_SIZE / 2 - 1;
    p1->y = BOARD_SIZE / 2 - 1;
    p1->speed = 0;
    p1->direction = 0;

    p2->x = BOARD_SIZE / 2 + 1;
    p2->y = BOARD_SIZE / 2 - 1;
    p2->speed = 0;
    p2->direction = 0;
}

void move_paddles(Paddle *p1, Paddle *p2)
{
    p1->y += p1->speed * p1->direction;

    if (p1->y < 0)
    {
        p1->direction = 1;
    }
    else if (p1->y >= BOARD_SIZE - 1)
    {
        p1->direction = -1;
    }

    p2->y += p2->speed * p2->direction;

    if (p2->y < 0)
    {
        p2->direction = 1;
    }
    else if (p2->y >= BOARD_SIZE - 1)
    {
        p2->direction = -1;
    }
}

int main()
{
    Paddle p1, p2;
    initialize_paddles(&p1, &p2);

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (1)
    {
        // Move the paddles
        move_paddles(&p1, &p2);

        // Check if the paddles have collided
        if (p1.x == p2.x && p1.y == p2.y)
        {
            // Randomly change the direction of one of the paddles
            p1.direction = rand() % 2 * 2 - 1;
        }

        // Update the positions of the paddles
        printf("P1: (%d, %d)\n", p1.x, p1.y);
        printf("P2: (%d, %d)\n", p2.x, p2.y);

        // Check if the game is over
        if (p1.y >= BOARD_SIZE - 1)
        {
            printf("Game over! P2 wins!\n");
            break;
        }
        else if (p2.y >= BOARD_SIZE - 1)
        {
            printf("Game over! P1 wins!\n");
            break;
        }
    }

    return 0;
}