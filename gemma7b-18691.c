//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 100

int main()
{
    char text[MAX_WORDS];
    printf("Enter text: ");
    fgets(text, MAX_WORDS, stdin);

    // Remove punctuation and convert to lowercase
    char *word = strtok(text, ".!?");
    char *words[MAX_WORDS];
    int word_count = 0;
    while (word)
    {
        words[word_count++] = word;
        word = strtok(NULL, ".!?");
    }

    // Calculate sentiment analysis
    int sentiment = 0;
    for (int i = 0; i < word_count; i++)
    {
        if (words[i][0] == 'a' || words[i][0] == 'e' || words[i][0] == 'i' || words[i][0] == 'o' || words[i][0] == 'u')
        {
            sentiment++;
        }
        else if (words[i][0] == 'c' || words[i][0] == 'f' || words[i][0] == 'h' || words[i][0] == 'p' || words[i][0] == 'r')
        {
            sentiment--;
        }
    }

    // Display sentiment analysis
    if (sentiment > 0)
    {
        printf("The text is positive.\n");
    }
    else if (sentiment < 0)
    {
        printf("The text is negative.\n");
    }
    else
    {
        printf("The text is neutral.\n");
    }

    return 0;
}