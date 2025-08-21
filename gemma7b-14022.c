//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 255

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];
    char words[MAX_WORDS][MAX_SENTENCE_LENGTH];

    printf("Enter a sentence: ");
    scanf("%s", sentence);

    // Tokenize the sentence into words
    char *token = strtok(sentence, " ");
    int wordIndex = 0;
    while (token)
    {
        strcpy(words[wordIndex++], token);
        token = strtok(NULL, " ");
    }

    // Calculate the word frequency
    int wordFrequency[MAX_WORDS] = {0};
    for (int i = 0; i < wordIndex; i++)
    {
        wordFrequency[words[i][0]]++;
    }

    // Identify the spam words
    char spamWords[MAX_WORDS][MAX_SENTENCE_LENGTH] = {"free", "lottery", "miracle", "prize"};
    int spamWordIndex = 0;
    for (int i = 0; i < MAX_WORDS; i++)
    {
        for (int j = 0; j < MAX_SENTENCE_LENGTH; j++)
        {
            if (strcmp(words[i], spamWords[spamWordIndex]) == 0)
            {
                spamWordIndex++;
            }
        }
    }

    // Print the spam words
    printf("The spam words in the sentence are: ");
    for (int i = 0; i < spamWordIndex; i++)
    {
        printf("%s ", spamWords[i]);
    }

    return 0;
}