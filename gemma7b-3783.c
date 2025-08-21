//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: creative
#include <stdio.h>
#include <stdlib.h>

void traverse_galaxy(int x, int y)
{
    // Magical stellar map
    int map[10][10] = {{0, 1, 0, 1, 0, 0, 0, 1, 0, 0},
                              {0, 1, 0, 1, 1, 0, 0, 1, 0, 0},
                              {0, 0, 1, 0, 0, 0, 0, 1, 0, 0},
                              {0, 1, 0, 1, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 1, 1, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
                              {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

    // Galactic navigation system
    int dx[] = {1, 0, -1, 0};
    int dy[] = {0, 1, 0, -1};

    // Travel through the galaxy
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            if (map[x][y] == 1)
            {
                printf("You are at coordinates (%d, %d).", x, y);
                printf("\n");

                // Random encounter
                int rand_num = rand() % 3;
                switch (rand_num)
                {
                    case 0:
                        printf("You encounter a friendly alien who offers you a gift of wisdom.");
                        break;
                    case 1:
                        printf("You encounter a hostile alien who challenges you to battle.");
                        break;
                    case 2:
                        printf("You encounter a mysterious alien who riddles you with questions.");
                        break;
                }

                // Move to the next location
                x += dx[rand_num];
                y += dy[rand_num];
            }
        }
    }
}

int main()
{
    traverse_galaxy(0, 0);

    return 0;
}