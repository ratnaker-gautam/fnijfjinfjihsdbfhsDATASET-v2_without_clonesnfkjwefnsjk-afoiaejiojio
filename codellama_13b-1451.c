//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: curious
/*
 * Sentiment Analysis Tool
 *
 * This program takes in a piece of text and outputs the sentiment of the text.
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Sentiment analysis functions
int isPositive(char *text);
int isNegative(char *text);

// Main function
int main() {
  // Get input text
  char text[100];
  printf("Enter a piece of text: ");
  fgets(text, 100, stdin);

  // Remove newline character from input
  text[strcspn(text, "\n")] = '\0';

  // Analyze sentiment
  int sentiment = 0;
  if (isPositive(text)) {
    sentiment = 1;
  } else if (isNegative(text)) {
    sentiment = -1;
  } else {
    sentiment = 0;
  }

  // Print sentiment
  if (sentiment == 1) {
    printf("The text is positive.\n");
  } else if (sentiment == -1) {
    printf("The text is negative.\n");
  } else {
    printf("The text is neutral.\n");
  }

  return 0;
}

// Function to check if text is positive
int isPositive(char *text) {
  // Check for positive keywords
  if (strstr(text, "great") || strstr(text, "good") || strstr(text, "amazing")) {
    return 1;
  }

  return 0;
}

// Function to check if text is negative
int isNegative(char *text) {
  // Check for negative keywords
  if (strstr(text, "bad") || strstr(text, "terrible") || strstr(text, "horrible")) {
    return -1;
  }

  return 0;
}