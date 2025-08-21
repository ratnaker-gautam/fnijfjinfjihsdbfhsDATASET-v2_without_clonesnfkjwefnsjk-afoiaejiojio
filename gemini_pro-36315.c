//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a spam message
#define MAX_SPAM_LENGTH 1024

// Define the minimum number of spam words required to trigger detection
#define MIN_SPAM_WORDS 5

// Define the list of spam words
char *spam_words[] = {
  "free",
  "money",
  "win",
  "prize",
  "offer",
  "click",
  "now",
  "hurry",
  "limited",
  "exclusive",
  "don't",
  "miss",
  "out",
  "guaranteed",
  "satisfaction",
  "risk",
  "free",
  "trial"
};

// Define the number of spam words
#define NUM_SPAM_WORDS (sizeof(spam_words) / sizeof(char *))

// Function to detect spam messages
int detect_spam(char *message) {
  // Initialize the spam word count
  int spam_word_count = 0;

  // Iterate over the spam words
  for (int i = 0; i < NUM_SPAM_WORDS; i++) {
    // Check if the spam word is present in the message
    if (strstr(message, spam_words[i]) != NULL) {
      // Increment the spam word count
      spam_word_count++;
    }
  }

  // Return whether the spam word count is greater than or equal to the minimum number of spam words required to trigger detection
  return spam_word_count >= MIN_SPAM_WORDS;
}

// Main function
int main() {
  // Get the spam message from the user
  char message[MAX_SPAM_LENGTH];
  printf("Enter the spam message: ");
  fgets(message, MAX_SPAM_LENGTH, stdin);

  // Detect whether the message is spam
  int is_spam = detect_spam(message);

  // Print the result
  if (is_spam) {
    printf("The message is spam.\n");
  } else {
    printf("The message is not spam.\n");
  }

  return 0;
}