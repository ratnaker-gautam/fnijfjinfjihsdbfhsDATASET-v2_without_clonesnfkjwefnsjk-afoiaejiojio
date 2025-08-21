//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int sentiment_analysis(char *text)
{
    int positive_words = 0, negative_words = 0, neutral_words = 0;
    char *positive_words_list[] = {"happy", "joy", "good", "excellent", "fine", "pleasant"};
    char *negative_words_list[] = {"sad", "angry", "bad", "terrible", "awful", "horrible"};
    char *neutral_words_list[] = {"neutral", "okay", "fine", "neither", "indifferent"};

    // Iterate over the text and count the occurrences of each word
    char *word = strtok(text, " ");
    while (word)
    {
        for (int i = 0; i < sizeof(positive_words_list) / sizeof(char *); i++)
        {
            if (strcmp(word, positive_words_list[i]) == 0)
            {
                positive_words++;
            }
        }

        for (int i = 0; i < sizeof(negative_words_list) / sizeof(char *); i++)
        {
            if (strcmp(word, negative_words_list[i]) == 0)
            {
                negative_words++;
            }
        }

        for (int i = 0; i < sizeof(neutral_words_list) / sizeof(char *); i++)
        {
            if (strcmp(word, neutral_words_list[i]) == 0)
            {
                neutral_words++;
            }
        }

        word = strtok(NULL, " ");
    }

    // Calculate the sentiment score
    int sentiment_score = (positive_words - negative_words) * 100 / (positive_words + negative_words + neutral_words);

    return sentiment_score;
}

int main()
{
    char text[] = "I am happy today. The weather is good and the sun is shining. However, I am also sad because I missed my friends. Overall, I am feeling fine.";

    int sentiment_score = sentiment_analysis(text);

    printf("Sentiment score: %d%%", sentiment_score);

    return 0;
}