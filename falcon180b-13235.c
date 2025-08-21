//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 100
#define WIDTH 100
#define SITE_SIZE 4
#define DROPS 100000

int site[HEIGHT][WIDTH];
int drops = 0;

void init()
{
    int i, j;
    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            site[i][j] = 0;
        }
    }
}

void percolate()
{
    int i, j, k, l, count = 0;
    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            if (site[i][j] == 1)
            {
                count++;
            }
        }
    }
    if (count == 0)
    {
        return;
    }
    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            if (site[i][j] == 1)
            {
                for (k = 0; k < SITE_SIZE; k++)
                {
                    for (l = 0; l < SITE_SIZE; l++)
                    {
                        if ((i + k < HEIGHT) && (j + l < WIDTH))
                        {
                            if (site[i + k][j + l] == 0)
                            {
                                site[i + k][j + l] = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}

void print()
{
    int i, j;
    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            if (site[i][j] == 1)
            {
                printf("*");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main()
{
    srand(time(NULL));
    int i, j;
    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            site[i][j] = rand() % 2;
        }
    }
    init();
    for (i = 0; i < DROPS; i++)
    {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        site[x][y] = 1;
        drops++;
    }
    percolate();
    printf("Drops: %d\n", drops);
    print();
    return 0;
}