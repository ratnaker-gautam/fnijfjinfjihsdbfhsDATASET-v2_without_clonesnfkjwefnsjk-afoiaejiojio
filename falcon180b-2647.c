//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 20
#define DROPS 500

int main()
{
    int i, j, k;
    int weather[HEIGHT][WIDTH];
    int drops[DROPS];
    FILE *fp;
    time_t t;

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            weather[i][j] = rand() % 3;
        }
    }

    for (k = 0; k < DROPS; k++)
    {
        drops[k] = rand() % (HEIGHT * WIDTH);
    }

    fp = fopen("weather.txt", "w");

    fprintf(fp, "Weather Simulation\n");
    fprintf(fp, "-----------------\n");

    for (i = 0; i < HEIGHT; i++)
    {
        for (j = 0; j < WIDTH; j++)
        {
            switch (weather[i][j])
            {
                case 0:
                    fprintf(fp, ". ");
                    break;
                case 1:
                    fprintf(fp, " * ");
                    break;
                case 2:
                    fprintf(fp, " @ ");
                    break;
            }
        }
        fprintf(fp, "\n");
    }

    for (k = 0; k < DROPS; k++)
    {
        i = drops[k] / WIDTH;
        j = drops[k] % WIDTH;

        switch (weather[i][j])
        {
            case 0:
                fprintf(fp, ". ");
                break;
            case 1:
                fprintf(fp, " * ");
                break;
            case 2:
                fprintf(fp, " @ ");
                break;
        }
    }

    fclose(fp);

    return 0;
}