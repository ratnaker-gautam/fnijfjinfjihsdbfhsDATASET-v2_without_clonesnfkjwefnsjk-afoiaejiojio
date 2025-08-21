//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: real-life
// Sentiment Analysis Tool Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_WORD_LENGTH 10

// Sentiment Analysis Function
bool analyze_sentiment(char* sentence) {
  int word_count = 0;
  int positive_words = 0;
  int negative_words = 0;
  bool is_positive = false;
  bool is_negative = false;

  // Split the sentence into individual words
  char* words[MAX_SENTENCE_LENGTH];
  char* word = strtok(sentence, " ");
  while (word != NULL) {
    words[word_count++] = word;
    word = strtok(NULL, " ");
  }

  // Analyze each word for sentiment
  for (int i = 0; i < word_count; i++) {
    if (strcmp(words[i], "great") == 0 || strcmp(words[i], "excellent") == 0 || strcmp(words[i], "amazing") == 0) {
      positive_words++;
      is_positive = true;
    } else if (strcmp(words[i], "bad") == 0 || strcmp(words[i], "terrible") == 0 || strcmp(words[i], "horrible") == 0) {
      negative_words++;
      is_negative = true;
    }
  }

  // Determine sentiment
  if (is_positive && is_negative) {
    return true;
  } else if (is_positive) {
    return true;
  } else if (is_negative) {
    return false;
  } else {
    return true;
  }
}

// Main Function
int main() {
  // Initialize variables
  char sentence[MAX_SENTENCE_LENGTH];
  bool is_positive;

  // Get input from user
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Analyze sentence for sentiment
  is_positive = analyze_sentiment(sentence);

  // Print result
  if (is_positive) {
    printf("The sentence is positive.\n");
  } else {
    printf("The sentence is negative.\n");
  }

  return 0;
}