//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Spam detection system using regular expressions

// A spam message is defined as a message that contains:
// - 3 or more exclamation marks (!).
// - 2 or more question marks (?).
// - The word "free" or "money".
// - The phrase "click here".

// A function to check if a message is spam
int is_spam(char *message) {
  // Check if the message contains 3 or more exclamation marks.
  if (strstr(message, "!!!") != NULL) {
    return 1;
  }

  // Check if the message contains 2 or more question marks.
  if (strstr(message, "?") != NULL) {
    return 1;
  } else if (strstr(message, "??") != NULL) {
    return 1;
  }

  // Check if the message contains the word "free" or "money".
  if (strstr(message, "free") != NULL) {
    return 1;
  } else if (strstr(message, "money") != NULL) {
    return 1;
  }

  // Check if the message contains the phrase "click here".
  if (strstr(message, "click here") != NULL) {
    return 1;
  }

  // The message is not spam.
  return 0;
}

// A function to test the spam detection system
int main() {
  // Create a list of messages.
  char *messages[] = {
    "This is not spam.",
    "This is spam!!!",
    "This is spam??",
    "This is spam. Click here for more information.",
    "This is spam. It contains the word \"free\".",
    "This is spam. It contains the word \"money\".",
  };

  // Test each message.
  for (int i = 0; i < 6; i++) {
    if (is_spam(messages[i])) {
      printf("%s is spam.\n", messages[i]);
    } else {
      printf("%s is not spam.\n", messages[i]);
    }
  }

  return 0;
}