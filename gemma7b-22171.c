//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Sentimental Analysis Tool - The Crystal Ball

int main()
{
  // Gather the text to analyze
  char text[1000] = "The quick brown fox jumps over the lazy dog. The sky is blue. The wind blows wild and free. I am happy and content.";

  // Calculate the sentiment score
  int sentiment_score = calculate_sentiment(text);

  // Print the sentiment score
  printf("The sentiment score is: %d\n", sentiment_score);

  // Interpret the sentiment score
  interpret_sentiment(sentiment_score);

  return 0;
}

int calculate_sentiment(char *text)
{
  // Count the number of positive and negative words in the text
  int num_positive = count_positive_words(text);
  int num_negative = count_negative_words(text);

  // Calculate the sentiment score
  int sentiment_score = (num_positive - num_negative) * 100 / (num_positive + num_negative);

  return sentiment_score;
}

void interpret_sentiment(int sentiment_score)
{
  // Determine the sentiment based on the score
  switch (sentiment_score)
  {
    case 100:
      printf("The text is extremely positive.\n");
      break;
    case 50:
      printf("The text is neutral.\n");
      break;
    case 0:
      printf("The text is extremely negative.\n");
      break;
    default:
      printf("The text is somewhere between positive and negative.\n");
      break;
  }
}

int count_positive_words(char *text)
{
  // Create an array of positive words
  char *positive_words[] = {"happy", "content", "joy", "love", "peace", "optimistic"};

  // Iterate over the text and count the number of positive words
  int num_positive_words = 0;
  for (int i = 0; i < strlen(text); i++)
  {
    for (int j = 0; j < 6; j++)
    {
      if (strcmp(text + i, positive_words[j]) == 0)
      {
        num_positive_words++;
      }
    }
  }

  return num_positive_words;
}

int count_negative_words(char *text)
{
  // Create an array of negative words
  char *negative_words[] = {"sad", "angry", "frustrated", "hate", "fear", "sadness"};

  // Iterate over the text and count the number of negative words
  int num_negative_words = 0;
  for (int i = 0; i < strlen(text); i++)
  {
    for (int j = 0; j < 6; j++)
    {
      if (strcmp(text + i, negative_words[j]) == 0)
      {
        num_negative_words++;
      }
    }
  }

  return num_negative_words;
}