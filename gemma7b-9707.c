//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: funny
#include <stdio.h>
#include <string.h>

#define MAX_SENTIMENT_LENGTH 256

int sentiment_analysis(char *sentence)
{
    int sentiment_score = 0;
    char *words[] = {"happy", "sad", "angry", "excited", "fearful"};

    for (int i = 0; i < 5; i++)
    {
        if (strstr(sentence, words[i]))
        {
            sentiment_score++;
        }
    }

    return sentiment_score;
}

int main()
{
    char sentence[MAX_SENTIMENT_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTIMENT_LENGTH, stdin);

    int sentiment_score = sentiment_analysis(sentence);

    switch (sentiment_score)
    {
        case 0:
            printf("Your sentence is neutral as a stoic monk on a Tuesday.\n");
            break;
        case 1:
            printf("Your sentence is as happy as a puppy playing in the park.\n");
            break;
        case 2:
            printf("Your sentence is sad as a lonely cat on a rainy night.\n");
            break;
        case 3:
            printf("Your sentence is angry as a politician on a campaign trail.\n");
            break;
        case 4:
            printf("Your sentence is excited as a child on Christmas morning.\n");
            break;
        case 5:
            printf("Your sentence is fearful as a skydiver without a parachute.\n");
            break;
    }

    return 0;
}