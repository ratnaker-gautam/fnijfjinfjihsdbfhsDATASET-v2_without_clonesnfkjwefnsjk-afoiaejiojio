//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: shocked
/*
 * C Spam Detection System
 *
 * This program is a simple example of a spam detection system in C.
 * It takes a message as input and checks if it contains any spammy words.
 * If it does, it will print a warning message and exit.
 *
 * Author: [Your Name]
 * Date: [Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the spammy words
const char* spammy_words[] = {
  "viagra",
  "pill",
  "prescription",
  "pharmacy",
  "order",
  "now",
  "urgent",
  "emergency",
  "help",
  "medicine",
};

// Function to check if a message contains spammy words
int contains_spammy_words(const char* message) {
  // Loop through each word in the message
  for (int i = 0; i < sizeof(spammy_words) / sizeof(spammy_words[0]); i++) {
    // Check if the message contains the current word
    if (strstr(message, spammy_words[i])) {
      // If it does, return 1 (true)
      return 1;
    }
  }
  // If the message does not contain any spammy words, return 0 (false)
  return 0;
}

int main() {
  // Get the message from the user
  char message[100];
  printf("Enter a message: ");
  fgets(message, sizeof(message), stdin);

  // Check if the message contains spammy words
  if (contains_spammy_words(message)) {
    // If it does, print a warning message and exit
    printf("Warning: Spam detected!\n");
    return 1;
  }

  // If the message does not contain spammy words, print a success message and exit
  printf("Message is clean!\n");
  return 0;
}