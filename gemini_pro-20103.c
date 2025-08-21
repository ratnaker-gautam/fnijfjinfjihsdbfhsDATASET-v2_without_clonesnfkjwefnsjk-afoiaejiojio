//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: curious
#include <stdio.h>
#include <stdlib.h>

// Function to check if a given string is spam
int isSpam(char *str) {

  // Check for common spam keywords
  char *keywords[] = {"free", "offer", "discount", "money", "win", "prize"};
  for (int i = 0; i < 6; i++) {
    if (strstr(str, keywords[i]) != NULL) {
      return 1;
    }
  }

  // Check for suspicious patterns
  if (strlen(str) > 100 || strstr(str, "http://") != NULL ||
      strstr(str, ".exe") != NULL || strstr(str, ".zip") != NULL) {
    return 1;
  }

  // Check for multiple exclamation marks or question marks
  int numExclamation = 0, numQuestion = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] == '!') {
      numExclamation++;
    } else if (str[i] == '?') {
      numQuestion++;
    }
  }
  if (numExclamation > 2 || numQuestion > 2) {
    return 1;
  }

  // Check for all caps or all lowercase
  int numCaps = 0, numLower = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] >= 'A' && str[i] <= 'Z') {
      numCaps++;
    } else if (str[i] >= 'a' && str[i] <= 'z') {
      numLower++;
    }
  }
  if (numCaps == strlen(str) || numLower == strlen(str)) {
    return 1;
  }

  // Return 0 if no spam indicators are found
  return 0;
}

int main() {

  // Get the input string
  char str[101];
  printf("Enter the string: ");
  scanf("%s", str);

  // Check if the string is spam
  int result = isSpam(str);

  // Print the result
  if (result == 1) {
    printf("The string is spam.\n");
  } else {
    printf("The string is not spam.\n");
  }

  return 0;
}