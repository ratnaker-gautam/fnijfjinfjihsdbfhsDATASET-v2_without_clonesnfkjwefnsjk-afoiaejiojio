//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The wasteland is a harsh and unforgiving place, and spam is no exception.
// This program will help you to detect and eliminate spam in your messages.

// Define the maximum length of a message.
#define MAX_MESSAGE_LENGTH 1024

// Define the minimum number of spam words to trigger a warning.
#define MIN_SPAM_WORDS 3

// Define the spam words list.
const char *spam_words[] = {
  "free",
  "money",
  "win",
  "prize",
  "offer",
  "sale",
  "discount",
  "click here",
  "buy now",
  "act now",
  "limited time",
  "don't miss out",
  "exclusive",
  "urgent",
  "important",
  "congratulations",
  "you're a winner",
  "you've been selected",
  "too good to be true",
  "too good to pass up",
  "once in a lifetime opportunity",
  "don't wait",
  "call now",
  "order now",
  "visit our website",
  "click the link below",
  "unsubscribe"
};

// Count the number of spam words in a message.
int count_spam_words(char *message) {
  int i, j, count = 0;

  for (i = 0; i < strlen(message); i++) {
    for (j = 0; j < sizeof(spam_words) / sizeof(char *); j++) {
      if (strstr(message + i, spam_words[j])) {
        count++;
        break;
      }
    }
  }

  return count;
}

// Check if a message is spam.
int is_spam(char *message) {
  int spam_word_count = count_spam_words(message);

  return spam_word_count >= MIN_SPAM_WORDS;
}

// Main function.
int main() {
  char message[MAX_MESSAGE_LENGTH];
  int is_spam_result;

  // Get the message from the user.
  printf("Enter a message: ");
  fgets(message, MAX_MESSAGE_LENGTH, stdin);

  // Check if the message is spam.
  is_spam_result = is_spam(message);

  // Print the result.
  if (is_spam_result) {
    printf("The message is spam.\n");
  } else {
    printf("The message is not spam.\n");
  }

  return 0;
}