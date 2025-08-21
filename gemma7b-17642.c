//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char sentiment_analysis(char *sentence)
    {
        int positive_words = 0;
        int negative_words = 0;
        char *positive_words_list[] = {"happy", "joy", "good", "excellent", "wonderful"};
        char *negative_words_list[] = {"sad", "sadness", "bad", "terrible", "awful"};

        for (int i = 0; i < 5; i++)
        {
            if (strstr(sentence, positive_words_list[i]))
            {
                positive_words++;
            }
            else if (strstr(sentence, negative_words_list[i]))
            {
                negative_words++;
            }
        }

        if (positive_words > negative_words)
        {
            return 'P';
        }
        else if (negative_words > positive_words)
        {
            return 'N';
        }
        else
        {
            return 'A';
        }
    }

    char sentence[100];
    printf("Enter a sentence: ");
    scanf("%s", sentence);

    char sentiment = sentiment_analysis(sentence);

    switch (sentiment)
    {
        case 'P':
            printf("Your sentence is positive.\n");
            break;
        case 'N':
            printf("Your sentence is negative.\n");
            break;
        case 'A':
            printf("Your sentence is ambiguous.\n");
            break;
    }

    return 0;
}