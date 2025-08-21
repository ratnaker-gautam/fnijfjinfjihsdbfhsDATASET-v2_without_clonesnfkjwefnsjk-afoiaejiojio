//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

// Define the maximum length of a spam message
#define MAX_SPAM_LEN 1024

// Define the Sherlock Holmes character
#define SHERLOCK "Sherlock Holmes"

// Define the Watson character
#define WATSON "Dr. Watson"

// Define the spam detection function
int detect_spam(char *message) {
  // Check if the message is too long
  if (strlen(message) > MAX_SPAM_LEN) {
    return 1;
  }

  // Check if the message contains any of the following spammy words
  char *spammy_words[] = {"free", "money", "prize", "offer", "click", "win"};
  for (int i = 0; i < sizeof(spammy_words) / sizeof(char *); i++) {
    if (strstr(message, spammy_words[i]) != NULL) {
      return 1;
    }
  }

  // Check if the message contains any of the following suspicious characters
  char *suspicious_characters[] = {"!", "?", "$", "#", "%", "&"};
  for (int i = 0; i < sizeof(suspicious_characters) / sizeof(char *); i++) {
    if (strchr(message, suspicious_characters[i]) != NULL) {
      return 1;
    }
  }

  // The message is not spam
  return 0;
}

int main() {
  // Sherlock Holmes and Dr. Watson are discussing a spam detection system
  printf("%s: Watson, I believe we have a case of spam on our hands.\n", SHERLOCK);
  printf("%s: Indeed, Holmes. The message appears to be from a Nigerian prince who is offering me a large sum of money if I provide him with my bank account number.\n", WATSON);
  printf("%s: It is clear that this is a scam, Watson. But how can we be sure that other messages are not spam as well?\n", SHERLOCK);
  printf("%s: I have been developing a spam detection system, Holmes. It analyzes the content of the message and looks for certain spammy words and suspicious characters.\n", WATSON);
  printf("%s: Excellent, Watson. Let us put your system to the test.\n", SHERLOCK);

  // Get the spam message from the user
  char message[MAX_SPAM_LEN];
  printf("Enter the spam message: ");
  fgets(message, MAX_SPAM_LEN, stdin);

  // Detect if the message is spam
  int is_spam = detect_spam(message);

  // Print the result
  if (is_spam) {
    printf("%s: The message is spam, Watson.\n", SHERLOCK);
  } else {
    printf("%s: The message is not spam, Watson.\n", SHERLOCK);
  }

  return 0;
}