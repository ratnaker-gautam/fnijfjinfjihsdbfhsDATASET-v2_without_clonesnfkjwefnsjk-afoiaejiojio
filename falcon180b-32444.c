//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50
#define DROPS 500

void initMap(char map[HEIGHT][WIDTH]);
void printMap(const char map[HEIGHT][WIDTH]);
void simulateWeather(char map[HEIGHT][WIDTH], int numDrops);

int main()
{
    srand(time(NULL));

    char weatherMap[HEIGHT][WIDTH];
    initMap(weatherMap);

    int numDrops = rand() % DROPS + 1;

    printf("Welcome to the Weather Simulation!\n");
    printf("Today's forecast: %d drops of rain\n", numDrops);

    simulateWeather(weatherMap, numDrops);

    return 0;
}

void initMap(char map[HEIGHT][WIDTH])
{
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            map[i][j] = '.';
        }
    }
}

void printMap(const char map[HEIGHT][WIDTH])
{
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void simulateWeather(char map[HEIGHT][WIDTH], int numDrops)
{
    int x, y;

    for (int i = 0; i < numDrops; i++)
    {
        x = rand() % WIDTH;
        y = rand() % HEIGHT;

        if (map[y][x] == '.')
        {
            map[y][x] = '*';
        }
    }

    printMap(map);
}