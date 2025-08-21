//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void main()
{
    char str[MAX];
    int i, word_count = 0, freq[MAX] = {0};
    FILE *fp;

    fp = fopen("text.txt", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    fscanf(fp, "%[^\n]%*c", str);
    fclose(fp);

    str[strcspn(str, "\n")] = '\0';

    for (i = 0; str[i] != '\0'; i++)
    {
        char word[MAX];
        int j = 0;

        word[j] = str[i];
        j++;

        while (str[i] && str[i] != ' ' && str[i] != '\0')
        {
            word[j] = str[i];
            j++;
            i++;
        }

        word[j] = '\0';

        if (strcmp(word, "") != 0)
        {
            word_count++;
            freq[word_count] = 1;
        }
    }

    printf("Word count: %d\n", word_count);

    for (i = 1; i <= word_count; i++)
    {
        printf("%s: %d\n", freq[i], i);
    }
}