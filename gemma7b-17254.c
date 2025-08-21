//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    time_t t;
    srand(time(&t));

    int w = rand() % 20 + 1;
    int h = rand() % 10 + 1;
    int d = rand() % 4 + 1;

    printf("Current Weather Simulation\n");
    printf("--------------------\n");
    printf("Wind Speed: %d miles per hour\n", w);
    printf("Height of Rain Clouds: %d feet\n", h);
    printf("Degree of Rain: %d percent\n", d);

    switch (w)
    {
        case 1:
            printf("Wind is gentle\n");
            break;
        case 2:
            printf("Wind is moderate\n");
            break;
        case 3:
            printf("Wind is strong\n");
            break;
        case 4:
            printf("Wind is fierce\n");
            break;
    }

    switch (h)
    {
        case 1:
            printf("Clouds are low\n");
            break;
        case 2:
            printf("Clouds are medium\n");
            break;
        case 3:
            printf("Clouds are high\n");
            break;
        case 4:
            printf("Clouds are very high\n");
            break;
    }

    switch (d)
    {
        case 1:
            printf("There is no rain\n");
            break;
        case 2:
            printf("There is a light drizzle\n");
            break;
        case 3:
            printf("There is a moderate rain\n");
            break;
        case 4:
            printf("There is a heavy rain\n");
            break;
    }

    printf("\n");
    printf("Have a pleasant day!\n");

    return 0;
}