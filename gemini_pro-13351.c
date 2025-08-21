//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a spam message
#define MAX_SPAM_LENGTH 1024

// Define the list of spam keywords
const char *spam_keywords[] = {
    "free",
    "money",
    "win",
    "prize",
    "urgent",
    "click",
    "here"
};

// Define the number of spam keywords
const int num_spam_keywords = sizeof(spam_keywords) / sizeof(spam_keywords[0]);

// Function to check if a message is spam
int is_spam(char *message) {
  // Check the message length
  if (strlen(message) > MAX_SPAM_LENGTH) {
    return 1;
  }

  // Check for spam keywords
  for (int i = 0; i < num_spam_keywords; i++) {
    if (strstr(message, spam_keywords[i]) != NULL) {
      return 1;
    }
  }

  // Return 0 if the message is not spam
  return 0;
}

// Function to handle incoming messages
void handle_messages(char **messages, int num_messages) {
  // Loop through the messages
  for (int i = 0; i < num_messages; i++) {
    // Check if the message is spam
    if (is_spam(messages[i])) {
      // Print a warning message
      printf("Warning: Spam message received from %s\n", messages[i]);
    } else {
      // Print the message
      printf("Message received from %s\n", messages[i]);
    }
  }
}

// Main function
int main() {
  // Define an array of messages
  char *messages[] = {
    "Free money! Click here to claim your prize!",
    "Urgent: You have won a free cruise!",
    "Win a new car! Enter now!",
    "This is not spam. Please ignore.",
    "Hello, how are you?",
  };

  // Define the number of messages
  int num_messages = sizeof(messages) / sizeof(messages[0]);

  // Handle the messages
  handle_messages(messages, num_messages);

  return 0;
}