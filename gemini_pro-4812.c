//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1024

// Function to determine the sentiment of a given sentence
int analyze_sentiment(char *sentence) {
  int positive_count = 0;
  int negative_count = 0;
  int neutral_count = 0;

  char *positive_words[] = {"love", "happy", "joy", "excited", "thrilled"};
  char *negative_words[] = {"hate", "sad", "angry", "depressed", "miserable"};

  // Convert the sentence to lowercase for easier comparison
  for (int i = 0; i < strlen(sentence); i++) {
    sentence[i] = tolower(sentence[i]);
  }

  // Tokenize the sentence into individual words
  char *token = strtok(sentence, " ");
  while (token != NULL) {
    // Check if the word is in the positive or negative list
    int found_positive = 0;
    int found_negative = 0;
    for (int i = 0; i < 5; i++) {
      if (strcmp(token, positive_words[i]) == 0) {
        found_positive = 1;
      } else if (strcmp(token, negative_words[i]) == 0) {
        found_negative = 1;
      }
    }

    // Increment the appropriate counter
    if (found_positive) {
      positive_count++;
    } else if (found_negative) {
      negative_count++;
    } else {
      neutral_count++;
    }

    // Get the next token
    token = strtok(NULL, " ");
  }

  // Determine the sentiment of the sentence based on the counts
  if (positive_count > negative_count) {
    return 1;  // Positive
  } else if (negative_count > positive_count) {
    return -1;  // Negative
  } else {
    return 0;  // Neutral
  }
}

int main() {
  // Get the sentence from the user
  char sentence[MAX_SENTENCE_LENGTH];
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Analyze the sentiment of the sentence
  int sentiment = analyze_sentiment(sentence);

  // Print the sentiment of the sentence
  if (sentiment == 1) {
    printf("The sentence is positive!\n");
  } else if (sentiment == -1) {
    printf("The sentence is negative!\n");
  } else {
    printf("The sentence is neutral!\n");
  }

  return 0;
}