//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 100

int main()
{
    char text[1000];
    char words[MAX_WORDS][20];
    int word_count = 0;
    int sentiment = 0;

    printf("Enter text: ");
    fgets(text, 1000, stdin);

    // Tokenize the text
    char *token = strtok(text, " ");
    while (token)
    {
        strcpy(words[word_count], token);
        word_count++;
        token = strtok(NULL, " ");
    }

    // Calculate sentiment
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

    // Print sentiment
    if (sentiment > 0)
    {
        printf("Sentiment: Positive\n");
    }
    else if (sentiment < 0)
    {
        printf("Sentiment: Negative\n");
    }
    else
    {
        printf("Sentiment: Neutral\n");
    }

    return 0;
}