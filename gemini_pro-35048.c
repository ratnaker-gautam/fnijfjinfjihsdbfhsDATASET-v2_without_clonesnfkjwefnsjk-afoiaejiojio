//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a spam message
#define MAX_SPAM_LENGTH 1024

// Define the minimum number of spam words required to trigger a spam alert
#define MIN_SPAM_WORDS 3

// Define an array of common spam words
char *spam_words[] = {"free", "money", "win", "prize", "offer", "click", "here"};

// Define the function to check if a message is spam
int is_spam(char *message) {
  // Initialize the number of spam words found to 0
  int spam_words_found = 0;

  // Check if the message is longer than the maximum spam length
  if (strlen(message) > MAX_SPAM_LENGTH) {
    return 1;
  }

  // Loop through the array of spam words
  for (int i = 0; i < sizeof(spam_words) / sizeof(char *); i++) {
    // Check if the current spam word is contained in the message
    if (strstr(message, spam_words[i]) != NULL) {
      // Increment the number of spam words found
      spam_words_found++;
    }
  }

  // Check if the number of spam words found is greater than or equal to the minimum number of spam words required to trigger a spam alert
  if (spam_words_found >= MIN_SPAM_WORDS) {
    return 1;
  } else {
    return 0;
  }
}

// Define the main function
int main() {
  // Get the user's input message
  char message[MAX_SPAM_LENGTH];
  printf("Enter your message: ");
  fgets(message, MAX_SPAM_LENGTH, stdin);

  // Check if the message is spam
  int is_spam_result = is_spam(message);

  // Print the result
  if (is_spam_result) {
    printf("Your message is spam.\n");
  } else {
    printf("Your message is not spam.\n");
  }

  return 0;
}