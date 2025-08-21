//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: satisfied
// C Spam Detection System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Spam filter function
int is_spam(char *message) {
  // Initialize spam score
  int score = 0;

  // Check for common spam words
  char *spam_words[] = {"free", "discount", "offer", "win", "prize"};
  for (int i = 0; i < sizeof(spam_words) / sizeof(char *); i++) {
    if (strstr(message, spam_words[i]) != NULL) {
      score++;
    }
  }

  // Check for excessive punctuation
  int punctuation_count = 0;
  for (int i = 0; message[i] != '\0'; i++) {
    if (strchr(".,?!:", message[i]) != NULL) {
      punctuation_count++;
    }
  }
  if (punctuation_count > strlen(message) / 20) {
    score++;
  }

  // Check for all caps
  if (strcmp(message, message)) {
    score++;
  }

  // Check for multiple spaces
  int space_count = 0;
  for (int i = 0; message[i] != '\0'; i++) {
    if (message[i] == ' ') {
      space_count++;
    }
  }
  if (space_count > strlen(message) / 10) {
    score++;
  }

  // Return spam score
  return score;
}

// Main function
int main() {
  // Get user input
  char message[1024];
  printf("Enter message: ");
  fgets(message, sizeof(message), stdin);

  // Check if message is spam
  int score = is_spam(message);

  // Print result
  if (score > 2) {
    printf("This message is likely spam.\n");
  } else {
    printf("This message is likely not spam.\n");
  }

  return 0;
}