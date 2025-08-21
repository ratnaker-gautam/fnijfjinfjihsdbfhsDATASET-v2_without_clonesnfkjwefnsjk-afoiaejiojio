//Falcon2-11B DATASET v1.0 Category: Terminal Based Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

int main()
{
    int grid[HEIGHT][WIDTH];
    int x, y, i, j, score, max_score = 0;
    char ch;
    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            grid[i][j] = rand() % 2;
        }
    }

    printf("Welcome to the Grid Game!\n");
    printf("The grid is %dx%d.\n", WIDTH, HEIGHT);

    while (1)
    {
        for (i = 0; i < HEIGHT; i++)
        {
            for (j = 0; j < WIDTH; j++)
            {
                printf("%c", grid[i][j] == 0? '.' : '#');
            }
            printf("\n");
        }
        printf("Score: %d\n", score);
        scanf("%c", &ch);

        if (ch == 'q')
        {
            printf("Game Over!\n");
            break;
        }

        for (i = 0; i < HEIGHT; i++)
        {
            for (j = 0; j < WIDTH; j++)
            {
                if (grid[i][j] == 0)
                {
                    grid[i][j] = rand() % 2;

                    if (grid[i][j] == 0)
                    {
                        score++;
                    }
                    else
                    {
                        score--;
                    }

                    if (score > max_score)
                    {
                        max_score = score;
                    }
                }
            }
        }
    }

    return 0;
}