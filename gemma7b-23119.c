//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SENTIMENT_ANALYSIS_MAGIC_NUMBER 42

int main() {
  char sentence[1024] = "The quick brown fox jumps over the lazy dog.";
  int sentiment_score = sentiment_analysis(sentence);

  if (sentiment_score > SENTIMENT_ANALYSIS_MAGIC_NUMBER) {
    printf("Positive sentiment!\n");
  } else if (sentiment_score < SENTIMENT_ANALYSIS_MAGIC_NUMBER) {
    printf("Negative sentiment!\n");
  } else {
    printf("Neutral sentiment!\n");
  }

  return 0;
}

int sentiment_analysis(char *sentence) {
  // Calculate the sentiment score of the sentence using a secret formula
  int score = (int)(0.2 * count_positives(sentence) - 0.5 * count_negatives(sentence) + 0.3 * count_neutrals(sentence));

  // Return the sentiment score
  return score;
}

int count_positives(char *sentence) {
  // Count the number of positive words in the sentence
  int count = 0;
  char *word = strtok(sentence, " ");
  while (word) {
    if (strcmp(word, "happy") == 0 || strcmp(word, "joy") == 0 || strcmp(word, "good") == 0) {
      count++;
    }
    word = strtok(NULL, " ");
  }
  return count;
}

int count_negatives(char *sentence) {
  // Count the number of negative words in the sentence
  int count = 0;
  char *word = strtok(sentence, " ");
  while (word) {
    if (strcmp(word, "sad") == 0 || strcmp(word, "angry") == 0 || strcmp(word, "bad") == 0) {
      count++;
    }
    word = strtok(NULL, " ");
  }
  return count;
}

int count_neutrals(char *sentence) {
  // Count the number of neutral words in the sentence
  int count = 0;
  char *word = strtok(sentence, " ");
  while (word) {
    if (strcmp(word, "neutral") == 0 || strcmp(word, "indifferent") == 0) {
      count++;
    }
    word = strtok(NULL, " ");
  }
  return count;
}