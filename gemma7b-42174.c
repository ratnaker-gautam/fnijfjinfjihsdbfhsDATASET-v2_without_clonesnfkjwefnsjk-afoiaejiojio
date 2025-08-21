//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 256

int sentiment_analysis(char *sentence)
{
  int sentiment_score = 0;
  char *words = malloc(MAX_SENTENCE_LENGTH);
  char *word = NULL;
  int i = 0;

  // Tokenize the sentence
  word = strtok(sentence, " ");
  while (word)
  {
    // Check if the word is a positive sentiment word
    if (strcmp(word, "happy") == 0 || strcmp(word, "joy") == 0 || strcmp(word, "good") == 0)
    {
      sentiment_score++;
    }
    // Check if the word is a negative sentiment word
    else if (strcmp(word, "sad") == 0 || strcmp(word, "angry") == 0 || strcmp(word, "bad") == 0)
    {
      sentiment_score--;
    }

    word = strtok(NULL, " ");
  }

  free(words);
  return sentiment_score;
}

int main()
{
  char sentence[MAX_SENTENCE_LENGTH];

  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  int sentiment_score = sentiment_analysis(sentence);

  if (sentiment_score > 0)
  {
    printf("The sentence is positive.\n");
  }
  else if (sentiment_score < 0)
  {
    printf("The sentence is negative.\n");
  }
  else
  {
    printf("The sentence is neutral.\n");
  }

  return 0;
}