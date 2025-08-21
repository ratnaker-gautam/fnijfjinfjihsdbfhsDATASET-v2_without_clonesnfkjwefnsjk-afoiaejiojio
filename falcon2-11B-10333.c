//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int main()
{
    char str[1000], word[100];
    int count = 0, i, j;
    char *p;

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    str[strcspn(str, "\n")] = '\0';

    p = strtok(str, " ");
    while (p!= NULL)
    {
        strcpy(word, p);

        for (i = 0; p[i]!= '\0'; i++)
        {
            if (isalpha(p[i]))
            {
                word[i] = tolower(p[i]);
            }
        }

        for (j = 0; word[j]!= '\0'; j++)
        {
            if (isalpha(word[j]))
            {
                if (count == 0)
                {
                    count = 1;
                }
                else
                {
                    count++;
                }
            }
        }

        p = strtok(NULL, " ");
    }

    printf("Word frequency: %d\n", count);

    return 0;
}