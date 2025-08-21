//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int sentiment_analysis(char *sentence)
{
    int i, sentiment = 0, length = strlen(sentence);
    char word[20];

    for (i = 0; i < length; i++)
    {
        word[0] = sentence[i];
        word[1] = '\0';

        if (word[0] >= 'a' && word[0] <= 'z')
        {
            sentiment += sentiment_analysis(sentence + i);
        }
        else
        {
            switch (word[0])
            {
                case 'a':
                    sentiment++;
                    break;
                case 'e':
                    sentiment--;
                    break;
                case 'i':
                    sentiment++;
                    break;
                case 'o':
                    sentiment--;
                    break;
                case 'u':
                    sentiment++;
                    break;
                case 'y':
                    sentiment--;
                    break;
            }
        }
    }

    return sentiment;
}

int main()
{
    char sentence[] = "I am very happy today. The weather is perfect and I am enjoying my time.";
    int sentiment = sentiment_analysis(sentence);
    printf("The sentiment of the sentence is: %d", sentiment);

    return 0;
}