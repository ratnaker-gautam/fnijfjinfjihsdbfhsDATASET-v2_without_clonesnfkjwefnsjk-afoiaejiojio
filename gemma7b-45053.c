//Gemma-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void itoa(int n, char *s)
{
    int i = 0;
    char num[10];

    if (n < 0)
    {
        s[0] = '-';
        n = -n;
    }

    do
    {
        num[i++] = n % 10 + '0';
        n /= 10;
    } while (n);

    num[i] = '\0';
    strcpy(s, num);
}

int main()
{
    char image[1024] = "C Image to ASCII Art Converter";
    int i, j;

    for (i = 0; image[i] != '\0'; i++)
    {
        for (j = 0; image[j] != '\0'; j++)
        {
            if (image[j] == 'C')
            {
                printf("%c ", 248);
            }
            else if (image[j] == 'I')
            {
                printf("%c ", 243);
            }
            else if (image[j] == 'M')
            {
                printf("%c ", 238);
            }
            else
            {
                printf("%c ", image[j]);
            }
        }
        printf("\n");
    }

    return 0;
}