//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 100

int main()
{
    char text[1000];
    char words[MAX_WORDS][20];
    int num_words = 0;
    int i, j, sentiment = 0;

    printf("Enter text: ");
    fgets(text, 1000, stdin);

    // Tokenize the text
    char *token = strtok(text, " ");
    while (token)
    {
        strcpy(words[num_words], token);
        num_words++;
        token = strtok(NULL, " ");
    }

    // Analyze sentiment
    for (i = 0; i < num_words; i++)
    {
        for (j = 0; j < 20; j++)
        {
            if (strcmp(words[i], "happy") == 0 || strcmp(words[i], "good") == 0)
            {
                sentiment++;
            }
            else if (strcmp(words[i], "sad") == 0 || strcmp(words[i], "bad") == 0)
            {
                sentiment--;
            }
        }
    }

    // Print sentiment
    if (sentiment > 0)
    {
        printf("The text has a positive sentiment.\n");
    }
    else if (sentiment < 0)
    {
        printf("The text has a negative sentiment.\n");
    }
    else
    {
        printf("The text has a neutral sentiment.\n");
    }

    return 0;
}