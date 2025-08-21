//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: Sherlock Holmes
/*
 * C Program to Perform Sentiment Analysis on a Text
 * in a Sherlock Holmes Style
 */

#include <stdio.h>
#include <string.h>

// Function to perform sentiment analysis on a text
void sentiment_analysis(char *text) {
  // Variables to store the positive and negative sentiment scores
  int positive = 0, negative = 0;

  // Loop through each word in the text
  while (*text != '\0') {
    // Check if the word is a positive word
    if (strstr(text, "good") || strstr(text, "happy") || strstr(text, "excited")) {
      positive++;
    }
    // Check if the word is a negative word
    else if (strstr(text, "bad") || strstr(text, "sad") || strstr(text, "angry")) {
      negative++;
    }
    // Skip to the next word
    while (*text != ' ' && *text != '\0') {
      text++;
    }
    text++;
  }

  // Print the sentiment analysis results
  if (positive > negative) {
    printf("The text expresses a positive sentiment.\n");
  }
  else if (negative > positive) {
    printf("The text expresses a negative sentiment.\n");
  }
  else {
    printf("The text expresses a neutral sentiment.\n");
  }
}

int main() {
  // Prompt the user to enter a text
  printf("Enter a text: ");
  char text[100];
  fgets(text, 100, stdin);

  // Perform sentiment analysis on the text
  sentiment_analysis(text);

  return 0;
}