//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 200

int main()
{
    char text[MAX_SENTENCE_LENGTH];
    char words[MAX_WORDS][MAX_WORDS];
    int numWords = 0;
    int i, j, k;

    printf("Enter text: ");
    fgets(text, MAX_SENTENCE_LENGTH, stdin);

    // Tokenize the text
    char *token = strtok(text, " ");
    while (token)
    {
        strcpy(words[numWords], token);
        numWords++;
        token = strtok(NULL, " ");
    }

    // Create a dictionary of common spam words
    char* spamWords[] = {"free", "lottery", "miracle", "prize", "offer"};
    int numSpamWords = 5;

    // Iterate over the words in the text
    for (i = 0; i < numWords; i++)
    {
        for (j = 0; j < numSpamWords; j++)
        {
            if (strcmp(words[i], spamWords[j]) == 0)
            {
                // Flag the sentence as spam
                for (k = 0; k < MAX_SENTENCE_LENGTH; k++)
                {
                    if (text[k] == '\n')
                    {
                        text[k] = '*';
                    }
                }
            }
        }
    }

    // Print the modified text
    printf("Modified text:\n");
    printf("%s", text);

    return 0;
}