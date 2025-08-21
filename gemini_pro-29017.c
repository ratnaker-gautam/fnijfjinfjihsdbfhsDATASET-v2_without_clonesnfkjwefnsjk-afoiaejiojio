//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the input text
#define MAX_TEXT_SIZE 1000

// Define the number of sentiment classes
#define NUM_SENTIMENT_CLASSES 3

// Define the sentiment classes
typedef enum {
  NEGATIVE,
  NEUTRAL,
  POSITIVE
} sentiment_class;

// Define the sentiment analysis function
sentiment_class sentiment_analysis(char *text) {
  // Initialize the sentiment score
  float sentiment_score = 0.0;

  // Iterate over the text and update the sentiment score
  for (int i = 0; i < strlen(text); i++) {
    char c = text[i];
    if (c >= 'a' && c <= 'z') {
      sentiment_score += (float)(c - 'a') / 26.0;
    } else if (c >= 'A' && c <= 'Z') {
      sentiment_score += (float)(c - 'A') / 26.0;
    } else if (c == ' ') {
      sentiment_score += 0.0;
    } else {
      sentiment_score -= 0.2;
    }
  }

  // Normalize the sentiment score
  sentiment_score /= (float)strlen(text);

  // Determine the sentiment class
  if (sentiment_score < -0.5) {
    return NEGATIVE;
  } else if (sentiment_score < 0.5) {
    return NEUTRAL;
  } else {
    return POSITIVE;
  }
}

// Define the main function
int main() {
  // Get the input text from the user
  char text[MAX_TEXT_SIZE];
  printf("Enter the text: ");
  fgets(text, MAX_TEXT_SIZE, stdin);

  // Perform sentiment analysis on the input text
  sentiment_class sentiment = sentiment_analysis(text);

  // Print the sentiment class
  switch (sentiment) {
    case NEGATIVE:
      printf("The sentiment of the text is negative.\n");
      break;
    case NEUTRAL:
      printf("The sentiment of the text is neutral.\n");
      break;
    case POSITIVE:
      printf("The sentiment of the text is positive.\n");
      break;
  }

  return 0;
}