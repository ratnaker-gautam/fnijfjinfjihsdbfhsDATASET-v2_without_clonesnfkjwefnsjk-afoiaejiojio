//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Define a function to calculate sentiment score
int calculate_sentiment_score(char *text) {
  // Convert text to lowercase
  char *lower_text = malloc(strlen(text) + 1);
  strcpy(lower_text, text);
  text = lower_text;

  // Count the number of occurrences of positive and negative words
  int positive_words_count = 0;
  char *positive_words[] = {"happy", "joy", "love", "good", "excellent"};
  for (int i = 0; i < 5; i++) {
    if (strstr(text, positive_words[i]) != NULL) {
      positive_words_count++;
    }
  }

  int negative_words_count = 0;
  char *negative_words[] = {"sad", "sadness", "hate", "anger", "terrible"};
  for (int i = 0; i < 5; i++) {
    if (strstr(text, negative_words[i]) != NULL) {
      negative_words_count++;
    }
  }

  // Calculate the sentiment score
  int sentiment_score = (positive_words_count - negative_words_count) * 100;

  // Free memory
  free(lower_text);

  return sentiment_score;
}

int main() {
  // Get the text to analyze
  char text[] = "I am happy today. I love to eat pizza.";

  // Calculate the sentiment score
  int sentiment_score = calculate_sentiment_score(text);

  // Print the sentiment score
  printf("The sentiment score is: %d", sentiment_score);

  return 0;
}