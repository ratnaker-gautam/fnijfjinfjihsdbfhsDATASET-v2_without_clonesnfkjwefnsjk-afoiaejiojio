//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: enthusiastic
#include <stdio.h>
#include <string.h>

int sentiment_analysis(char *sentence)
{
  int positive_words = 0, negative_words = 0, neutral_words = 0;
  char *positive_words_array[] = {"happy", "joy", "good", "excellent", "wonderful"};
  char *negative_words_array[] = {"sad", "sadness", "bad", "terrible", "awful"};
  char *neutral_words_array[] = {"neutral", "okay", "fine", "meh", "indifferent"};

  // Iterate over the sentence words
  char *word = strtok(sentence, " ");
  while (word)
  {
    // Check if the word is positive
    for (int i = 0; i < 5; i++)
    {
      if (strcmp(word, positive_words_array[i]) == 0)
      {
        positive_words++;
      }
    }

    // Check if the word is negative
    for (int i = 0; i < 5; i++)
    {
      if (strcmp(word, negative_words_array[i]) == 0)
      {
        negative_words++;
      }
    }

    // Check if the word is neutral
    for (int i = 0; i < 5; i++)
    {
      if (strcmp(word, neutral_words_array[i]) == 0)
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
  char sentence[] = "I am happy and excited about this project.";

  int sentiment_score = sentiment_analysis(sentence);

  printf("The sentiment score for the sentence: %s is %d%%.\n", sentence, sentiment_score);

  return 0;
}