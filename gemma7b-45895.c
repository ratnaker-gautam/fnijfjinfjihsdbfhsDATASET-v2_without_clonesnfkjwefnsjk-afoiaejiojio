//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: Claude Shannon
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_CARS 10
#define MAX_TRACK_LENGTH 100

typedef struct Car
{
    int x;
    int y;
    int speed;
    int direction;
} Car;

Car cars[MAX_NUM_CARS];

void initializeCars()
{
    for (int i = 0; i < MAX_NUM_CARS; i++)
    {
        cars[i].x = rand() % MAX_TRACK_LENGTH;
        cars[i].y = rand() % MAX_TRACK_LENGTH;
        cars[i].speed = rand() % 5 + 1;
        cars[i].direction = rand() % 4;
    }
}

void moveCars()
{
    for (int i = 0; i < MAX_NUM_CARS; i++)
    {
        switch (cars[i].direction)
        {
            case 0:
                cars[i].x++;
                break;
            case 1:
                cars[i].y++;
                break;
            case 2:
                cars[i].x--;
                break;
            case 3:
                cars[i].y--;
                break;
        }

        cars[i].x = (cars[i].x + MAX_TRACK_LENGTH) % MAX_TRACK_LENGTH;
        cars[i].y = (cars[i].y + MAX_TRACK_LENGTH) % MAX_TRACK_LENGTH;
    }
}

void drawTrack()
{
    for (int i = 0; i < MAX_TRACK_LENGTH; i++)
    {
        for (int j = 0; j < MAX_TRACK_LENGTH; j++)
        {
            int isCarHere = 0;
            for (int k = 0; k < MAX_NUM_CARS; k++)
            {
                if (cars[k].x == i && cars[k].y == j)
                {
                    isCarHere = 1;
                }
            }

            if (isCarHere)
            {
                printf("C");
            }
            else
            {
                printf(".");
            }
        }

        printf("\n");
    }
}

int main()
{
    initializeCars();
    moveCars();
    drawTrack();

    return 0;
}