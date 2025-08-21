//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100

int main()
{
    char text[MAX_WORDS];
    char words[MAX_WORDS][MAX_WORDS];
    int numWords = 0;
    int i, j, k;

    printf("Enter text: ");
    fgets(text, MAX_WORDS, stdin);

    // Tokenize the text
    char *token = strtok(text, " ");
    while (token)
    {
        strcpy(words[numWords], token);
        numWords++;
        token = strtok(NULL, " ");
    }

    // Analyze the words
    for (i = 0; i < numWords; i++)
    {
        for (j = 0; j < numWords; j++)
        {
            if (i != j && strcmp(words[i], words[j]) == 0)
            {
                // Word duplication detected
                printf("WARNING: Word '%s' is duplicated.\n", words[i]);
            }
        }
    }

    // Check for common spam words
    char *spamWords[] = {"free", "lottery", "miracle", "prize", "offer"};
    for (k = 0; k < 5; k++)
    {
        for (i = 0; i < numWords; i++)
        {
            if (strcmp(words[i], spamWords[k]) == 0)
            {
                // Spam word detected
                printf("WARNING: Word '%s' is a common spam word.\n", words[i]);
            }
        }
    }

    return 0;
}