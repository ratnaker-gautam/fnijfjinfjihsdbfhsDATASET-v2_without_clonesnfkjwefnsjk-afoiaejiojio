//Gemma-7B DATASET v1.0 Category: Pixel Art Generator ; Style: irregular
#include <stdlib.h>
#include <time.h>

int main()
{
    int w = 128;
    int h = 64;
    int pixels[w * h];

    srand(time(NULL));

    for(int y = 0; y < h; y++)
    {
        for(int x = 0; x < w; x++)
        {
            pixels[x + w * y] = rand() % 2 ? 0 : 255;
        }
    }

    for(int y = 0; y < h; y++)
    {
        for(int x = 0; x < w; x++)
        {
            if(pixels[x + w * y] == 255)
            {
                pixels[x + w * y] = 0;
            }
        }
    }

    for(int y = 0; y < h; y++)
    {
        for(int x = 0; x < w; x++)
        {
            pixels[x + w * y] = pixels[x + w * y] * 2;
        }
    }

    system("clear");

    for(int y = 0; y < h; y++)
    {
        for(int x = 0; x < w; x++)
        {
            printf("%c ", pixels[x + w * y] ? '#' : '.');
        }
        printf("\n");
    }

    return 0;
}