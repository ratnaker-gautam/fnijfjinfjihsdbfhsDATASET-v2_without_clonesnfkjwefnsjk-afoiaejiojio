//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Spam detection function
int is_spam(char *message) {
  // Check for common spam keywords
  char *keywords[] = {"free", "money", "offer", "discount", "buy now"};
  for (int i = 0; i < sizeof(keywords) / sizeof(keywords[0]); i++) {
    if (strstr(message, keywords[i]) != NULL) {
      return 1;
    }
  }

  // Check for excessive exclamation points
  int exclamation_count = 0;
  for (int i = 0; i < strlen(message); i++) {
    if (message[i] == '!') {
      exclamation_count++;
    }
  }
  if (exclamation_count > 3) {
    return 1;
  }

  // Check for all caps
  if (strcmp(message, message) == 0) {
    return 1;
  }

  // Check for suspicious URLs
  char *urls[] = {"http://", "https://", "www."};
  for (int i = 0; i < sizeof(urls) / sizeof(urls[0]); i++) {
    if (strstr(message, urls[i]) != NULL) {
      return 1;
    }
  }

  // Check for suspicious email addresses
  char *email_addresses[] = {"@gmail.com", "@yahoo.com", "@hotmail.com"};
  for (int i = 0; i < sizeof(email_addresses) / sizeof(email_addresses[0]); i++) {
    if (strstr(message, email_addresses[i]) != NULL) {
      return 1;
    }
  }

  // If none of the above checks are met, the message is not spam
  return 0;
}

// Main function
int main() {
  // Get the message from the user
  char message[1024];
  printf("Enter the message to check for spam: ");
  fgets(message, sizeof(message), stdin);

  // Check if the message is spam
  int is_spam_result = is_spam(message);

  // Print the result
  if (is_spam_result == 1) {
    printf("The message is spam.\n");
  } else {
    printf("The message is not spam.\n");
  }

  return 0;
}