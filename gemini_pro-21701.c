//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// START: Function to classify a message as spam or not
int classify(char *message) {
  int spamScore = 0;

  // Check for common spam words and phrases
  char *spamKeywords[] = {"FREE", "CASH", "WIN", "URGENT", "GUARANTEED", "VIAGRA", "ENLARGE"};
  for (int i = 0; i < 7; i++) {
    if (strstr(message, spamKeywords[i])) spamScore += 10;
  }

  // Check for excessive exclamation marks
  int exclamationCount = 0;
  for (int i = 0; message[i] != '\0'; i++) {
    if (message[i] == '!') exclamationCount++;
  }
  if (exclamationCount > 3) spamScore += 5;

  // Check for all-caps messages
  int capsCount = 0;
  for (int i = 0; message[i] != '\0'; i++) {
    if (message[i] >= 'A' && message[i] <= 'Z') capsCount++;
  }
  if (capsCount == strlen(message)) spamScore += 15;

  // Check for suspicious characters
  int strangeCharCount = 0;
  for (int i = 0; message[i] != '\0'; i++) {
    if (message[i] < 32 || message[i] > 126) strangeCharCount++;
  }
  if (strangeCharCount > 2) spamScore += 5;

  // Return the spam score
  return spamScore;
}
// END: Function to classify a message as spam or not

int main() {
  // Initialize variables
  char *messages[] = {"WIN FREE CASH TODAY!", "Urgent: Your account has been hacked!", "Enlarge Your Manhood", "New offer: Guaranteed income for life!",
                      "Get paid to watch videos, work from home!", "VIAGRA! Best prices on the web", "Hello there! Just wanted to say hi :-)",
                      "This is a genuine business offer.", "Don't miss out on this incredible opportunity!"};
  int classifiedMessages[9];
  int i, j;

  // Classify the messages
  for (i = 0; i < 9; i++) {
    classifiedMessages[i] = classify(messages[i]);
  }

  // Print the results
  printf("Spam Detection Results:\n\n");
  for (i = 0; i < 9; i++) {
    if (classifiedMessages[i] >= 50) {
      printf("Message %d: SPAM (%d points)\n", i + 1, classifiedMessages[i]);
    } else {
      printf("Message %d: NOT SPAM (%d points)\n", i + 1, classifiedMessages[i]);
    }
  }

  return 0;
}