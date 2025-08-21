//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 1000

int main()
{
    char str[MAX];
    printf("Enter a sentence: ");
    scanf("%[^\n]%*c", str);

    int sentiment = sentiment_analysis(str);

    switch (sentiment)
    {
        case 0:
            printf("Neutral\n");
            break;
        case 1:
            printf("Positive\n");
            break;
        case -1:
            printf("Negative\n");
            break;
    }

    return 0;
}

int sentiment_analysis(char *str)
{
    int i, sentiment = 0;
    char word[MAX];

    // Tokenize the sentence
    char *ptr = str;
    while (ptr)
    {
        strcpy(word, ptr);
        ptr += strcspn(ptr, " ");

        // Analyze the word
        if (strcmp(word, "good") == 0 || strcmp(word, "great") == 0 || strcmp(word, "excellent") == 0)
        {
            sentiment++;
        }
        else if (strcmp(word, "bad") == 0 || strcmp(word, "awful") == 0 || strcmp(word, "terrible") == 0)
        {
            sentiment--;
        }
    }

    return sentiment;
}