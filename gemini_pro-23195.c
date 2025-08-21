//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Initialize a string
  char str[] = "Hello, world!";

  // Print the original string
  printf("Original string: %s\n", str);

  // Reverse the string using a loop
  int len = strlen(str);
  for (int i = 0; i < len / 2; i++) {
    char temp = str[i];
    str[i] = str[len - i - 1];
    str[len - i - 1] = temp;
  }

  // Print the reversed string
  printf("Reversed string: %s\n", str);

  // Convert the string to uppercase using a loop
  for (int i = 0; i < len; i++) {
    str[i] = toupper(str[i]);
  }

  // Print the uppercase string
  printf("Uppercase string: %s\n", str);

  // Convert the string to lowercase using a loop
  for (int i = 0; i < len; i++) {
    str[i] = tolower(str[i]);
  }

  // Print the lowercase string
  printf("Lowercase string: %s\n", str);

  // Convert the string to title case using a loop
  str[0] = toupper(str[0]);
  for (int i = 1; i < len; i++) {
    if (str[i - 1] == ' ') {
      str[i] = toupper(str[i]);
    } else {
      str[i] = tolower(str[i]);
    }
  }

  // Print the title case string
  printf("Title case string: %s\n", str);

  // Convert the string to camel case using a loop
  str[0] = tolower(str[0]);
  for (int i = 1; i < len; i++) {
    if (str[i - 1] == ' ') {
      str[i] = toupper(str[i]);
    } else {
      str[i] = tolower(str[i]);
    }
  }

  // Print the camel case string
  printf("Camel case string: %s\n", str);

  // Convert the string to snake case using a loop
  for (int i = 0; i < len; i++) {
    if (str[i] == ' ') {
      str[i] = '_';
    }
  }

  // Print the snake case string
  printf("Snake case string: %s\n", str);

  // Convert the string to kebab case using a loop
  for (int i = 0; i < len; i++) {
    if (str[i] == ' ') {
      str[i] = '-';
    }
  }

  // Print the kebab case string
  printf("Kebab case string: %s\n", str);

  // Convert the string to pascal case using a loop
  str[0] = toupper(str[0]);
  for (int i = 1; i < len; i++) {
    if (str[i - 1] == ' ') {
      str[i] = toupper(str[i]);
    } else {
      str[i] = tolower(str[i]);
    }
  }

  // Print the pascal case string
  printf("Pascal case string: %s\n", str);

  return 0;
}