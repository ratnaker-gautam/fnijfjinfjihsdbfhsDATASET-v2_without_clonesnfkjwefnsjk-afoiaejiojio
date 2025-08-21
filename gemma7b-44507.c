//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int i, n, k, x, y, z;
    char ch, str[100], buffer[100];
    FILE *fp;

    n = 0;
    k = 0;
    x = 0;
    y = 0;
    z = 0;

    fp = fopen(" ebook.txt", "r");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fscanf(fp, "%c", &ch) != EOF)
    {
        if (ch == 'a')
        {
            n++;
        }
        else if (ch == 'b')
        {
            k++;
        }
        else if (ch == 'c')
        {
            x++;
        }
        else if (ch == 'd')
        {
            y++;
        }
        else if (ch == 'e')
        {
            z++;
        }
    }

    fclose(fp);

    printf("Number of occurrences of each letter:\n");
    printf("a: %d\n", n);
    printf("b: %d\n", k);
    printf("c: %d\n", x);
    printf("d: %d\n", y);
    printf("e: %d\n", z);

    return 0;
}