//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define SENTIMENT_ANALYSIS_THRESHOLD 0.8

// Function to calculate sentiment score
double calculateSentimentScore(char *text)
{
  // Count the number of positive and negative words in the text
  int numPositiveWords = countPositiveWords(text);
  int numNegativeWords = countNegativeWords(text);

  // Calculate the sentiment score
  double sentimentScore = (numPositiveWords - numNegativeWords) / (double)(numPositiveWords + numNegativeWords);

  // Return the sentiment score
  return sentimentScore;
}

// Function to count the number of positive words in the text
int countPositiveWords(char *text)
{
  // Create an array of positive words
  char *positiveWords[] = {"happy", "joy", "good", "excellent", "great", "wonderful"};

  // Iterate over the text and count the number of positive words
  int numPositiveWords = 0;
  for (int i = 0; i < strlen(text); i++)
  {
    for (int j = 0; j < 6; j++)
    {
      if (strcmp(text + i, positiveWords[j]) == 0)
      {
        numPositiveWords++;
      }
    }
  }

  // Return the number of positive words
  return numPositiveWords;
}

// Function to count the number of negative words in the text
int countNegativeWords(char *text)
{
  // Create an array of negative words
  char *negativeWords[] = {"sad", "angry", "bad", "terrible", "awful", "horrible"};

  // Iterate over the text and count the number of negative words
  int numNegativeWords = 0;
  for (int i = 0; i < strlen(text); i++)
  {
    for (int j = 0; j < 6; j++)
    {
      if (strcmp(text + i, negativeWords[j]) == 0)
      {
        numNegativeWords++;
      }
    }
  }

  // Return the number of negative words
  return numNegativeWords;
}

// Main function
int main()
{
  // Get the text to analyze
  char text[] = "I am happy that I am alive. However, I am also sad that I have to work so much.";

  // Calculate the sentiment score
  double sentimentScore = calculateSentimentScore(text);

  // Print the sentiment score
  if (sentimentScore >= SENTIMENT_ANALYSIS_THRESHOLD)
  {
    printf("The text is positive.\n");
  }
  else
  {
    printf("The text is negative.\n");
  }

  return 0;
}