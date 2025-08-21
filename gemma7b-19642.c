//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100

int main()
{
    char str[1000];
    char words[MAX_WORDS][20];
    int num_words = 0;
    int i, j, k, flag = 0;

    printf("Enter text: ");
    fgets(str, 1000, stdin);

    // Tokenize the text
    char *ptr = str;
    while (ptr)
    {
        char *word = strtok(ptr, " ");
        if (word)
        {
            strcpy(words[num_words], word);
            num_words++;
        }
        ptr = strtok(NULL, " ");
    }

    // Analyze the words
    for (i = 0; i < num_words; i++)
    {
        for (j = 0; j < MAX_WORDS; j++)
        {
            if (strcmp(words[i], words[j]) == 0)
            {
                flag = 1;
            }
        }
    }

    // Print the result
    if (flag)
    {
        printf("Spam detected!");
    }
    else
    {
        printf("No spam detected.");
    }

    return 0;
}