//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our very own spam detector, a guardian of the inbox
int main() {
  // Let's set the scene with some email content
  char emailContent[] =
      "Get rich quick! Click here for a secret investment opportunity!";

  // Time to analyze the content for suspicious patterns
  int spamScore = 0;

  // We're on the lookout for urgent words
  char *urgentWords[] = {"now", "today", "urgent", "limited time"};
  for (int i = 0; i < 4; i++) {
    if (strstr(emailContent, urgentWords[i]) != NULL) {
      spamScore += 5;
    }
  }

  // Watch out for exclamation marks, they're a bit too enthusiastic
  int exclamationCount = 0;
  for (int i = 0; i < strlen(emailContent); i++) {
    if (emailContent[i] == '!') {
      exclamationCount++;
    }
  }
  if (exclamationCount > 2) {
    spamScore += 3;
  }

  // All caps text? That's a red flag
  int capsCount = 0;
  for (int i = 0; i < strlen(emailContent); i++) {
    if (emailContent[i] >= 'A' && emailContent[i] <= 'Z') {
      capsCount++;
    }
  }
  if (capsCount > strlen(emailContent) / 2) {
    spamScore += 5;
  }

  // Suspicious links? We'll check for those
  int linkCount = 0;
  char *linkPatterns[] = {"http://", "https://", "www."};
  for (int i = 0; i < 3; i++) {
    if (strstr(emailContent, linkPatterns[i]) != NULL) {
      linkCount++;
    }
  }
  if (linkCount > 1) {
    spamScore += 10;
  }

  // Let's put our investigation to the test
  if (spamScore > 15) {
    printf(
        "**ALERT**\nThis email is a prime suspect for spam. Its spam score is %d.\n",
        spamScore);
  } else {
    printf("This email seems to be legitimate. Whew!\n");
  }

  return 0;
}