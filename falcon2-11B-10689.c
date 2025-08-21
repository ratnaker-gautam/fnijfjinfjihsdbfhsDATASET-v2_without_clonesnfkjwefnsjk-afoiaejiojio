//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(time(NULL));
    int x = 0, y = 0, dx = 0, dy = 0;
    int maze[10][10] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
    };
    int score = 0;
    int ghostx = 4, ghosty = 4;
    int fruitx = 4, fruity = 4;

    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 10; j++)
        {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    printf("Press 'p' to play and 'q' to quit\n");
    char c;
    while (c!= 'q')
    {
        printf("\nScore: %d\n", score);
        printf("Fruit: (%d, %d)\n", fruitx, fruity);
        printf("Ghost: (%d, %d)\n", ghostx, ghosty);
        printf("Press 'p' to play, 'q' to quit\n");
        scanf(" %c", &c);

        if (c == 'p')
        {
            while (1)
            {
                dx = rand() % 4 - 2;
                dy = rand() % 4 - 2;

                if (dx == 0 && dy == 0)
                {
                    dx = rand() % 4 - 2;
                    dy = rand() % 4 - 2;
                }

                x += dx;
                y += dy;

                if (x < 0 || x >= 10 || y < 0 || y >= 10)
                {
                    if (x == ghostx && y == ghosty)
                    {
                        score++;
                        printf("Score: %d\n", score);
                        ghostx = rand() % 10 + 1;
                        ghosty = rand() % 10 + 1;
                        fruitx = rand() % 10 + 1;
                        fruity = rand() % 10 + 1;
                    }
                    else
                    {
                        fruitx = rand() % 10 + 1;
                        fruity = rand() % 10 + 1;
                    }
                }

                maze[x][y] = 1;
                maze[fruitx][fruity] = 2;
                maze[ghostx][ghosty] = 3;

                printf("Score: %d\n", score);
                printf("Fruit: (%d, %d)\n", fruitx, fruity);
                printf("Ghost: (%d, %d)\n", ghostx, ghosty);

                for (int i = 0; i < 10; i++)
                {
                    for (int j = 0; j < 10; j++)
                    {
                        printf("%d ", maze[i][j]);
                    }
                    printf("\n");
                }

                if (x == fruitx && y == fruity)
                {
                    printf("You ate the fruit!\n");
                    fruitx = rand() % 10 + 1;
                    fruity = rand() % 10 + 1;
                    score++;
                    printf("Score: %d\n", score);
                }

                if (x == ghostx && y == ghosty)
                {
                    printf("Ghost ate you!\n");
                    break;
                }

                c = getchar();
            }
        }
    }

    return 0;
}