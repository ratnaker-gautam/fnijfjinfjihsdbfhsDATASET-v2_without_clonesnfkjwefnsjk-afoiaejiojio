//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int main()
{
    char str[1000];
    printf("Enter text: ");
    fgets(str, 1000, stdin);

    int sentiment = analyze_sentiment(str);

    if (sentiment == 0)
    {
        printf("Neutral\n");
    }
    else if (sentiment == 1)
    {
        printf("Positive\n");
    }
    else if (sentiment == -1)
    {
        printf("Negative\n");
    }

    return 0;
}

int analyze_sentiment(char *str)
{
    int i, sentiment = 0, count = 0;
    char word[20];

    for (i = 0; str[i] != '\0'; i++)
    {
        word[0] = str[i];

        if (isupper(word[0]))
        {
            word[0] = tolower(word[0]);
        }

        if (strcmp(word, "sad") == 0 || strcmp(word, "sorry") == 0 || strcmp(word, "bad") == 0)
        {
            sentiment--;
            count++;
        }
        else if (strcmp(word, "happy") == 0 || strcmp(word, "good") == 0 || strcmp(word, "great") == 0)
        {
            sentiment++;
            count++;
        }
    }

    if (count == 0)
    {
        return 0;
    }

    return sentiment / count;
}