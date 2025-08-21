//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000

int main()
{
    char **words = (char**)malloc(MAX_WORDS * sizeof(char*));
    char text[] = "This text contains many words, some of which are repeated. The number of unique words in this text is quite high. However, the frequency of each word is not necessarily high.";

    int numWords = 0;
    char *wordPtr = strtok(text, " ");
    while (wordPtr)
    {
        int wordExists = 0;
        for (int i = 0; i < numWords; i++)
        {
            if (strcmp(wordPtr, words[i]) == 0)
            {
                wordExists = 1;
                break;
            }
        }

        if (!wordExists)
        {
            words[numWords++] = strdup(wordPtr);
        }
    }

    int wordFreq[MAX_WORDS];
    for (int i = 0; i < numWords; i++)
    {
        wordFreq[i] = 0;
        for (int j = 0; j < numWords; j++)
        {
            if (strcmp(words[i], words[j]) == 0)
            {
                wordFreq[i]++;
            }
        }
    }

    for (int i = 0; i < numWords; i++)
    {
        printf("%s: %d\n", words[i], wordFreq[i]);
    }

    free(words);

    return 0;
}