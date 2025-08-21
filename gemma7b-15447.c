//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 255

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];
    char words[MAX_WORDS][MAX_SENTENCE_LENGTH];
    int numWords = 0;
    char spamFlag = 0;

    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Tokenize the sentence into words
    char *p = sentence;
    while (p)
    {
        char *word = strtok(p, " ");
        if (word)
        {
            strcpy(words[numWords], word);
            numWords++;
        }
        p = strtok(NULL, " ");
    }

    // Check if the sentence contains spam words
    char *spamWords[] = {"adult", "lottery", "miracle", "free", "prize"};
    for (int i = 0; i < numWords; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (strcmp(words[i], spamWords[j]) == 0)
            {
                spamFlag = 1;
            }
        }
    }

    // Print the spam flag
    if (spamFlag)
    {
        printf("Spam flag: ON\n");
    }
    else
    {
        printf("Spam flag: OFF\n");
    }

    return 0;
}