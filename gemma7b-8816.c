//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 256

int sentiment_analysis(char *sentence)
{
  int sentiment = 0;
  char *words[] = {"happy", "sad", "angry", "fearful", "excited"};
  int i = 0;

  // Iterate over the list of words
  for (i = 0; i < 5; i++)
  {
    // Check if the word is in the sentence
    if (strstr(sentence, words[i]) != NULL)
    {
      // Assign points based on the word's sentiment
      switch (i)
      {
        case 0:
          sentiment += 3;
          break;
        case 1:
          sentiment -= 2;
          break;
        case 2:
          sentiment -= 1;
          break;
        case 3:
          sentiment -= 1;
          break;
        case 4:
          sentiment += 1;
          break;
      }
    }
  }

  return sentiment;
}

int main()
{
  char sentence[MAX_SENTENCE_LENGTH];

  // Get the sentence from the user
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Analyze the sentiment of the sentence
  int sentiment = sentiment_analysis(sentence);

  // Display the sentiment
  if (sentiment > 0)
  {
    printf("The sentiment of the sentence is positive.\n");
  }
  else if (sentiment < 0)
  {
    printf("The sentiment of the sentence is negative.\n");
  }
  else
  {
    printf("The sentiment of the sentence is neutral.\n");
  }

  return 0;
}