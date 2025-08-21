//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the sentiment of a given text
int sentiment_analysis(char *text) {
  int positive_words = 0, negative_words = 0, neutral_words = 0;
  int total_words = 0;

  // Tokenize the text into individual words
  char *token = strtok(text, " ");
  while (token != NULL) {
    // Check each word for sentiment
    if (strcmp(token, "happy") == 0 || strcmp(token, "joy") == 0 ||
        strcmp(token, "excited") == 0 || strcmp(token, "thrilled") == 0) {
      positive_words++;
    } else if (strcmp(token, "sad") == 0 || strcmp(token, "depressed") == 0 ||
        strcmp(token, "disappointed") == 0) {
      negative_words++;
    } else {
      neutral_words++;
    }

    // Update the total number of words
    total_words++;

    // Get the next token
    token = strtok(NULL, " ");
  }

  // Calculate the sentiment score
  float sentiment_score = (positive_words * 100) / total_words;

  // Print the sentiment score
  printf("Sentiment score: %f\n", sentiment_score);

  return sentiment_score;
}

int main() {
  char text[] = "I love this delicious cake! It's so yummy and moist. I can't wait to have more.";

  // Call the sentiment analysis function
  int sentiment = sentiment_analysis(text);

  // Print the sentiment score
  printf("Sentiment score: %d\n", sentiment);

  return 0;
}