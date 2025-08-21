//Gemma-7B DATASET v1.0 Category: QR code generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 25
#define HEIGHT 25

int main()
{
    char data[] = "Hello, world!";
    int x, y, i, j;

    system("clear");

    // Draw the top border
    for(x = 0; x < WIDTH; x++)
    {
        for(y = 0; y < HEIGHT; y++)
        {
            if(x == 0 && y == 0)
            {
                printf("+");
            }
            else
            {
                printf("-");
            }
        }
        printf("\n");
    }

    // Print the data
    for(i = 0; i < strlen(data); i++)
    {
        for(j = 0; j < WIDTH; j++)
        {
            if(j == 0)
            {
                printf(" ");
            }
            else if((i + 1) % 5 == 0)
            {
                printf("%c", data[i]);
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }

    // Draw the bottom border
    for(x = 0; x < WIDTH; x++)
    {
        for(y = 0; y < HEIGHT; y++)
        {
            if(x == 0 && y == HEIGHT - 1)
            {
                printf("+");
            }
            else
            {
                printf("-");
            }
        }
        printf("\n");
    }

    return 0;
}