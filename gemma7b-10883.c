//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define LEFT_BOUND 0
#define RIGHT_BOUND 50

void draw_invaders()
{
    int i, j;
    for(i = 0; i < 5; i++)
    {
        for(j = 0; j < 10; j++)
        {
            if((i == 0) || (i == 4) || (j == 0) || (j == 9))
            {
                printf("=");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_invaders()
{
    int i, j;
    for(i = 0; i < 5; i++)
    {
        for(j = 0; j < 10; j++)
        {
            if(j == RIGHT_BOUND)
            {
                for(i = 0; i < 5; i++)
                {
                    printf("=");
                }
                printf("\n");
                for(i = 0; i < 5; i++)
                {
                    printf(" ");
                }
                printf("\n");
                j = LEFT_BOUND;
            }
            else
            {
                printf(" ");
            }
        }
    }
}

int main()
{
    int score = 0;
    while(1)
    {
        draw_invaders();
        move_invaders();
        score++;
        printf("Score: %d\n", score);
        if(score == 10)
        {
            printf("Congratulations! You won!");
            break;
        }
    }

    return 0;
}