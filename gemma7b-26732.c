//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>

void itoa(int n, char *s)
{
    int i = 0;
    char num[10];

    if (n < 0)
    {
        num[0] = '-';
        n = -n;
    }

    while (n)
    {
        int digit = n % 10;
        num[i++] = digit + '0';
        n /= 10;
    }

    num[i] = '\0';
    strcpy(s, num);
}

int main()
{
    char image[1024] = "C Image to ASCII Art Converter";

    int width = 50;
    int height = 10;

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (image[x] == 'C')
            {
                printf("C");
            }
            else if (image[x] == 'I')
            {
                printf("I");
            }
            else if (image[x] == 'M')
            {
                printf("M");
            }
            else if (image[x] == 'A')
            {
                printf("A");
            }
            else
            {
                printf(" ");
            }
        }

        printf("\n");
    }

    return 0;
}