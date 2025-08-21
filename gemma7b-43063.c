//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: genius
#include <stdio.h>
#include <string.h>

int main()
{
    char sentiment_analysis[1000] = "The movie was amazing, but the acting was terrible. The plot was predictable, but the special effects were impressive. Overall, I would recommend seeing the movie.";

    // Calculate the sentiment score
    int sentiment_score = calculate_sentiment_score(sentiment_analysis);

    // Print the sentiment score
    printf("Sentiment score: %d", sentiment_score);

    return 0;
}

int calculate_sentiment_score(char *text)
{
    int score = 0;

    // Count the number of positive words
    int num_positive_words = count_positive_words(text);

    // Count the number of negative words
    int num_negative_words = count_negative_words(text);

    // Calculate the sentiment score
    score = (num_positive_words - num_negative_words) / 2;

    return score;
}

int count_positive_words(char *text)
{
    char *positive_words[] = {"amazing", "impressive", "wonderful", "great", "fantastic"};

    int num_positive_words = 0;

    for (int i = 0; i < 5; i++)
    {
        if (strstr(text, positive_words[i]) != NULL)
        {
            num_positive_words++;
        }
    }

    return num_positive_words;
}

int count_negative_words(char *text)
{
    char *negative_words[] = {"terrible", "predictable", "bad", "awful", "horrible"};

    int num_negative_words = 0;

    for (int i = 0; i < 5; i++)
    {
        if (strstr(text, negative_words[i]) != NULL)
        {
            num_negative_words++;
        }
    }

    return num_negative_words;
}