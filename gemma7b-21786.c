//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 200

int main()
{
    char sentence[MAX_SENTENCE_LENGTH];
    char words[MAX_WORDS][MAX_SENTENCE_LENGTH];
    int word_count = 0;
    int sentiment = 0;

    printf("Enter a sentence: ");
    getline(stdin, sentence, MAX_SENTENCE_LENGTH);

    // Tokenize the sentence into words
    char *token = strtok(sentence, " ");
    while (token)
    {
        strcpy(words[word_count], token);
        word_count++;
        token = strtok(NULL, " ");
    }

    // Calculate the sentiment of the sentence
    for (int i = 0; i < word_count; i++)
    {
        if (words[i][0] == 'n' || words[i][0] == 'a' || words[i][0] == 'e' || words[i][0] == 'o')
        {
            sentiment++;
        }
        else if (words[i][0] == 'p' || words[i][0] == 't' || words[i][0] == 'h' || words[i][0] == 'f')
        {
            sentiment--;
        }
    }

    // Print the sentiment of the sentence
    if (sentiment > 0)
    {
        printf("The sentiment of the sentence is positive.\n");
    }
    else if (sentiment < 0)
    {
        printf("The sentiment of the sentence is negative.\n");
    }
    else
    {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}