//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int main()
{
    char str[1000];
    printf("Enter a sentence: ");
    fgets(str, 1000, stdin);

    // Convert the sentence to lowercase and remove punctuation
    char *lower = str;
    char *punc = strchr(lower, '.');
    if (punc)
    {
        *punc = '\0';
    }
    lower = tolower(lower);

    // Calculate the sentiment of the sentence
    int sentiment = 0;
    for (int i = 0; i < strlen(lower); i++)
    {
        if (isupper(lower[i]))
        {
            sentiment--;
        }
        else if (islower(lower[i]))
        {
            sentiment++;
        }
    }

    // Print the sentiment of the sentence
    if (sentiment > 0)
    {
        printf("The sentence is positive.\n");
    }
    else if (sentiment < 0)
    {
        printf("The sentence is negative.\n");
    }
    else
    {
        printf("The sentence is neutral.\n");
    }

    return 0;
}