//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char str[1000];
    printf("Enter a sentence: ");
    fgets(str, 1000, stdin);

    // Remove punctuation from the sentence
    char *p = str;
    char *q = str;
    while (*p)
    {
        if (!((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z')))
        {
            *q = *p;
            q++;
        }
        p++;
    }

    // Convert the sentence into lowercase
    char lower[1000];
    strcpy(lower, str);
    for (int i = 0; i < strlen(lower); i++)
    {
        lower[i] = tolower(lower[i]);
    }

    // Calculate the sentiment of the sentence
    int sentiment = 0;
    char *word = strtok(lower, " ");
    while (word)
    {
        if (strcmp(word, "happy") == 0)
        {
            sentiment++;
        }
        else if (strcmp(word, "sad") == 0)
        {
            sentiment--;
        }
        word = strtok(NULL, " ");
    }

    // Print the sentiment of the sentence
    printf("The sentiment of the sentence is: ");
    if (sentiment > 0)
    {
        printf("Positive");
    }
    else if (sentiment < 0)
    {
        printf("Negative");
    }
    else
    {
        printf("Neutral");
    }

    return 0;
}