//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char str[1000];
    int i, j, k, l, n, count = 0, max_count = 0, word_count = 0;
    FILE *fp;

    fp = fopen("book.txt", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    fscanf(fp, "%[^\n]%*c", str);
    fclose(fp);

    n = strlen(str);
    for (i = 0; i < n; i++)
    {
        if (str[i] == ' ')
        {
            word_count++;
        }
    }

    printf("Total number of words in the text: %d\n", word_count);

    for (i = 0; i < n; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            count++;
        }
    }

    printf("Total number of letters in the text: %d\n", count);

    for (i = 0; i < n; i++)
    {
        if (str[i] == '.')
        {
            max_count = fmax(max_count, count);
            count = 0;
        }
    }

    printf("Maximum number of letters in a sentence: %d\n", max_count);

    return 0;
}