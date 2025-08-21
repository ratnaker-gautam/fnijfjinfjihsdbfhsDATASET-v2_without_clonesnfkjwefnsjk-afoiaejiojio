//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCE_LENGTH 256

int sentiment_analysis(char *sentence) {
  int sentiment_score = 0;
  char *words = sentence;
  char *word;

  // Tokenize the sentence into words
  word = strtok(words, " ");

  // Iterate over the words and count their sentiment
  while (word) {
    if (strcmp(word, "happy") == 0) {
      sentiment_score++;
    } else if (strcmp(word, "sad") == 0) {
      sentiment_score--;
    } else if (strcmp(word, "angry") == 0) {
      sentiment_score -= 2;
    }
    word = strtok(NULL, " ");
  }

  // Return the sentiment score
  return sentiment_score;
}

int main() {
  char sentence[MAX_SENTENCE_LENGTH];

  // Get the sentence from the user
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Analyze the sentiment of the sentence
  int sentiment_score = sentiment_analysis(sentence);

  // Display the sentiment score
  if (sentiment_score > 0) {
    printf("The sentiment of the sentence is positive.\n");
  } else if (sentiment_score < 0) {
    printf("The sentiment of the sentence is negative.\n");
  } else {
    printf("The sentiment of the sentence is neutral.\n");
  }

  return 0;
}