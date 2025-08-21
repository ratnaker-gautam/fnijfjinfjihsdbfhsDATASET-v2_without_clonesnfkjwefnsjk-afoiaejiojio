//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 256

int main() {
  char sentence[MAX_SENTENCE_LENGTH];
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  int sentiment = analyzeSentiment(sentence);

  switch (sentiment) {
    case 0:
      printf("Neutral\n");
      break;
    case 1:
      printf("Positive\n");
      break;
    case -1:
      printf("Negative\n");
      break;
  }

  return 0;
}

int analyzeSentiment(char *sentence) {
  // Count the occurrences of positive and negative words
  int positiveWordsCount = countPositiveWords(sentence);
  int negativeWordsCount = countNegativeWords(sentence);

  // Calculate the sentiment score
  int sentimentScore = (positiveWordsCount - negativeWordsCount) / 2;

  return sentimentScore;
}

int countPositiveWords(char *sentence) {
  // Create an array of positive words
  char *positiveWords[] = {"happy", "joy", "love", "good", "excellent"};

  // Iterate over the sentence and count the occurrences of positive words
  int count = 0;
  for (int i = 0; i < 5; i++) {
    if (strstr(sentence, positiveWords[i]) != NULL) {
      count++;
    }
  }

  return count;
}

int countNegativeWords(char *sentence) {
  // Create an array of negative words
  char *negativeWords[] = {"sad", "hate", "angry", "bad", "terrible"};

  // Iterate over the sentence and count the occurrences of negative words
  int count = 0;
  for (int i = 0; i < 5; i++) {
    if (strstr(sentence, negativeWords[i]) != NULL) {
      count++;
    }
  }

  return count;
}