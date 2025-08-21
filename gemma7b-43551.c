//Gemma-7B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define MAP_SIZE 10
#define NUM_SIMS 1000

int main()
{
    int i, j, sim_num, map[MAP_SIZE][MAP_SIZE], water_level[MAP_SIZE][MAP_SIZE];
    srand(time(NULL));

    for (sim_num = 0; sim_num < NUM_SIMS; sim_num++)
    {
        for (i = 0; i < MAP_SIZE; i++)
        {
            for (j = 0; j < MAP_SIZE; j++)
            {
                map[i][j] = rand() % 2;
                water_level[i][j] = 0;
            }
        }

        for (i = 0; i < MAP_SIZE; i++)
        {
            for (j = 0; j < MAP_SIZE; j++)
            {
                if (map[i][j] == 1)
                {
                    water_level[i][j] = 1;
                    if (j > 0 && water_level[i][j - 1] == 1)
                        water_level[i][j] = 2;
                    if (i > 0 && water_level[i - 1][j] == 1)
                        water_level[i][j] = 2;
                }
            }
        }

        for (i = 0; i < MAP_SIZE; i++)
        {
            for (j = 0; j < MAP_SIZE; j++)
            {
                printf("%d ", water_level[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}