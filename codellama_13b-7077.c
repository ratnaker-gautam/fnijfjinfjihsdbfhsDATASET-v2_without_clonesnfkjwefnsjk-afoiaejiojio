//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: introspective
// Sentiment Analysis Tool

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Sentiment analysis function
int sentiment_analysis(char *text) {
  // Initialize variables
  int positive = 0, negative = 0, neutral = 0;
  char *positive_words[] = {"happy", "good", "exciting", "amazing"};
  char *negative_words[] = {"sad", "bad", "boring", "disappointing"};

  // Loop through each word in the text
  char *word = strtok(text, " ");
  while (word != NULL) {
    // Check if word is a positive word
    for (int i = 0; i < 4; i++) {
      if (strcmp(word, positive_words[i]) == 0) {
        positive++;
        break;
      }
    }

    // Check if word is a negative word
    for (int i = 0; i < 4; i++) {
      if (strcmp(word, negative_words[i]) == 0) {
        negative++;
        break;
      }
    }

    // Check if word is neutral
    if (positive == 0 && negative == 0) {
      neutral++;
    }

    // Move to next word
    word = strtok(NULL, " ");
  }

  // Determine sentiment
  if (positive > negative) {
    printf("Positive sentiment\n");
  } else if (negative > positive) {
    printf("Negative sentiment\n");
  } else {
    printf("Neutral sentiment\n");
  }

  return 0;
}

int main() {
  char text[100];

  // Get input from user
  printf("Enter text: ");
  fgets(text, 100, stdin);

  // Call sentiment analysis function
  sentiment_analysis(text);

  return 0;
}