//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Romeo and Juliet style spam detection system

// Function to check if a string contains any of the following keywords:
// "free", "money", "prize", "win", "offer", "sale", "discount", "clearance"
int isSpam(char *str) {
  char *keywords[] = {"free", "money", "prize", "win", "offer", "sale", "discount", "clearance"};
  int numKeywords = sizeof(keywords) / sizeof(char *);

  for (int i = 0; i < numKeywords; i++) {
    if (strstr(str, keywords[i]) != NULL) {
      return 1;
    }
  }

  return 0;
}

// Function to check if a string contains any of the following punctuation marks:
// "!", "?", ".", ",", ":", ";", "-"
int containsPunctuation(char *str) {
  char *punctuation[] = {"!", "?", ".", ",", ":", ";", "-"};
  int numPunctuation = sizeof(punctuation) / sizeof(char *);

  for (int i = 0; i < numPunctuation; i++) {
    if (strchr(str, punctuation[i]) != NULL) {
      return 1;
    }
  }

  return 0;
}

// Function to check if a string is all uppercase
int isAllUppercase(char *str) {
  int len = strlen(str);

  for (int i = 0; i < len; i++) {
    if (islower(str[i])) {
      return 0;
    }
  }

  return 1;
}

// Function to check if a string contains any HTML tags
int containsHTML(char *str) {
  if (strstr(str, "<") != NULL || strstr(str, ">") != NULL) {
    return 1;
  }

  return 0;
}

int main() {
  char *str = "**FREE** money! Click here to win a prize!";

  // Check if the string is spam
  if (isSpam(str) || containsPunctuation(str) || isAllUppercase(str) || containsHTML(str)) {
    printf("This is spam.\n");
  } else {
    printf("This is not spam.\n");
  }

  return 0;
}