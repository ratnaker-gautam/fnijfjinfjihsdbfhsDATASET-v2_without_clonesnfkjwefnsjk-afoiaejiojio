//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RAIN 10
#define MAX_SNOW 10
#define MAX_WIND 10

int main()
{
    int rain, snow, wind, i, j;
    char board[5][5];

    // Initialize the board
    for(i = 0; i < 5; i++)
    {
        for(j = 0; j < 5; j++)
        {
            board[i][j] = ' ';
        }
    }

    // Simulate rain
    rain = rand() % MAX_RAIN;
    for(i = 0; i < rain; i++)
    {
        board[rand() % 5][rand() % 5] = 'R';
    }

    // Simulate snow
    snow = rand() % MAX_SNOW;
    for(i = 0; i < snow; i++)
    {
        board[rand() % 5][rand() % 5] = 'S';
    }

    // Simulate wind
    wind = rand() % MAX_WIND;
    for(i = 0; i < wind; i++)
    {
        int direction = rand() % 4;
        switch(direction)
        {
            case 0:
                board[rand() % 5][rand() % 5] = 'W';
                break;
            case 1:
                board[rand() % 5][rand() % 5] = 'E';
                break;
            case 2:
                board[rand() % 5][rand() % 5] = 'S';
                break;
            case 3:
                board[rand() % 5][rand() % 5] = 'N';
                break;
        }
    }

    // Print the board
    for(i = 0; i < 5; i++)
    {
        for(j = 0; j < 5; j++)
        {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}