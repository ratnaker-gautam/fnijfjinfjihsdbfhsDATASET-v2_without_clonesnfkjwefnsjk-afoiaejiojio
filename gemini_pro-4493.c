//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants for the different types of messages
#define LEGITIMATE_MESSAGE 0
#define SPAM_MESSAGE 1
#define UNSOLICITED_MESSAGE 2

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create an array of messages
  char *messages[] = {
    "Help me! I'm trapped in a bunker!",
    "I have food and water. Can you help me?",
    "I need medical attention. Please help me!",
    "This is a scam. Do not reply.",
    "You have won a free cruise!",
    "Click here to claim your free prize!",
    "This is a test message. Please ignore."
  };

  // Create an array of message types
  int message_types[] = {
    LEGITIMATE_MESSAGE,
    LEGITIMATE_MESSAGE,
    LEGITIMATE_MESSAGE,
    SPAM_MESSAGE,
    SPAM_MESSAGE,
    SPAM_MESSAGE,
    UNSOLICITED_MESSAGE
  };

  // Get the number of messages
  int num_messages = sizeof(messages) / sizeof(char *);

  // Loop through the messages
  for (int i = 0; i < num_messages; i++) {
    // Check if the message is spam
    int message_type = message_types[i];
    if (message_type == SPAM_MESSAGE) {
      printf("SPAM: %s\n", messages[i]);
    } else if (message_type == UNSOLICITED_MESSAGE) {
      printf("UNSOLICITED: %s\n", messages[i]);
    } else {
      printf("LEGITIMATE: %s\n", messages[i]);
    }
  }

  return 0;
}