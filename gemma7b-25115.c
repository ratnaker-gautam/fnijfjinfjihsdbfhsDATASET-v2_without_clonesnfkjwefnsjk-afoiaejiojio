//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: peaceful
#include <stdio.h>
#include <string.h>

int sentiment_analysis(char *sentence)
{
    int positive_words = 0, negative_words = 0, neutral_words = 0;
    char *positive_words_array[] = {"happy", "joy", "good", "excellent", "wonderful"};
    char *negative_words_array[] = {"sad", "angry", "bad", "terrible", "awful"};
    char *neutral_words_array[] = {"neutral", "indifferent", "okay", "fine", "meh"};

    // Iterate over the sentence words
    char *word = strtok(sentence, " ");
    while (word)
    {
        // Check if the word is positive, negative, or neutral
        for (int i = 0; i < 5; i++)
        {
            if (strcmp(word, positive_words_array[i]) == 0)
            {
                positive_words++;
            }
            else if (strcmp(word, negative_words_array[i]) == 0)
            {
                negative_words++;
            }
            else if (strcmp(word, neutral_words_array[i]) == 0)
            {
                neutral_words++;
            }
        }

        word = strtok(NULL, " ");
    }

    // Calculate the sentiment score
    int sentiment_score = (positive_words - negative_words) * 100 / (positive_words + negative_words);

    // Return the sentiment score
    return sentiment_score;
}

int main()
{
    char sentence[100] = "I am happy and excited about this project.";

    int sentiment_score = sentiment_analysis(sentence);

    printf("The sentiment score for the sentence: %s is %d.\n", sentence, sentiment_score);

    return 0;
}