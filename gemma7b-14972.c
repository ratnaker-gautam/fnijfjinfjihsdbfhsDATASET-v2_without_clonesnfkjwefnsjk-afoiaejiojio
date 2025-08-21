//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: shape shifting
#include <stdio.h>
#include <string.h>

int main()
{
    char sentiment_analysis(char *text)
    {
        int length = strlen(text);
        int positive_words = 0;
        int negative_words = 0;
        char *positive_words_list[] = {"happy", "joy", "good", "excellent", "wonderful"};
        char *negative_words_list[] = {"sad", "angry", "bad", "terrible", "awful"};

        for (int i = 0; i < length; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (strstr(text, positive_words_list[j]) != NULL)
                {
                    positive_words++;
                }
                else if (strstr(text, negative_words_list[j]) != NULL)
                {
                    negative_words++;
                }
            }
        }

        if (positive_words > negative_words)
        {
            return 'P';
        }
        else
        {
            return 'N';
        }
    }

    char text[] = "I am happy and excited about this project.";
    char sentiment = sentiment_analysis(text);

    switch (sentiment)
    {
        case 'P':
            printf("The text is positive.\n");
            break;
        case 'N':
            printf("The text is negative.\n");
            break;
        default:
            printf("Error.\n");
            break;
    }

    return 0;
}