//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the sentiment dictionary
const char *positive_words[] = {"good", "great", "excellent", "awesome", "superb"};
const char *negative_words[] = {"bad", "terrible", "horrible", "awful", "atrocious"};

// Get the sentiment of a given text
int get_sentiment(const char *text) {
  // Initialize the sentiment score
  int sentiment = 0;

  // Tokenize the text and count the positive and negative words
  char *token = strtok(text, " ");
  while (token != NULL) {
    // Check if the token is a positive word
    for (int i = 0; i < sizeof(positive_words) / sizeof(char *); i++) {
      if (strcmp(token, positive_words[i]) == 0) {
        sentiment++;
        break;
      }
    }

    // Check if the token is a negative word
    for (int i = 0; i < sizeof(negative_words) / sizeof(char *); i++) {
      if (strcmp(token, negative_words[i]) == 0) {
        sentiment--;
        break;
      }
    }

    // Get the next token
    token = strtok(NULL, " ");
  }

  // Return the sentiment score
  return sentiment;
}

// Print the sentiment of a given text
void print_sentiment(const char *text) {
  // Get the sentiment score
  int sentiment = get_sentiment(text);

  // Print the sentiment score
  printf("The sentiment of the text is %d\n", sentiment);
}

// Main function
int main() {
  // Get the text from the user
  char text[1024];
  printf("Enter the text: ");
  fgets(text, sizeof(text), stdin);

  // Print the sentiment of the text
  print_sentiment(text);

  return 0;
}