//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: romantic
#include <stdio.h>
#include <string.h>

int sentiment_analysis(char *sentence)
{
    int positive_words = 0;
    int negative_words = 0;
    char *positive_words_list[] = {"happy", "joy", "love", "good", "pleasant", "beautiful"};
    char *negative_words_list[] = {"sad", "hate", "fear", "awful", "terrible", "disgust"};

    // Iterate over the sentence words
    char *word = strtok(sentence, " ");
    while (word)
    {
        // Check if the word is in the positive words list
        for (int i = 0; i < sizeof(positive_words_list) / sizeof(char *); i++)
        {
            if (strcmp(word, positive_words_list[i]) == 0)
            {
                positive_words++;
            }
        }

        // Check if the word is in the negative words list
        for (int i = 0; i < sizeof(negative_words_list) / sizeof(char *); i++)
        {
            if (strcmp(word, negative_words_list[i]) == 0)
            {
                negative_words++;
            }
        }

        word = strtok(NULL, " ");
    }

    // Calculate the sentiment score
    int sentiment_score = (positive_words - negative_words) * 100;

    return sentiment_score;
}

int main()
{
    char sentence[] = "I am in love with you, my dear.";
    int sentiment_score = sentiment_analysis(sentence);

    printf("Sentiment score: %d", sentiment_score);

    return 0;
}