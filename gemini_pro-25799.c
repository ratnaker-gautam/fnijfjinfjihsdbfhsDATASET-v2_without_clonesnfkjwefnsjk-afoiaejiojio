//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char *string = "Hello, world!";
  int length = strlen(string);

  printf("String: %s\n", string);
  printf("Length: %d\n", length);

  // Reverse the string
  for (int i = 0, j = length - 1; i < length / 2; i++, j--) {
    char temp = string[i];
    string[i] = string[j];
    string[j] = temp;
  }

  printf("Reversed string: %s\n", string);

  // Remove duplicate characters
  char *new_string = malloc(length);
  int new_length = 0;
  for (int i = 0; i < length; i++) {
    if (strchr(new_string, string[i]) == NULL) {
      new_string[new_length++] = string[i];
    }
  }
  new_string[new_length] = '\0';

  printf("String with duplicate characters removed: %s\n", new_string);

  // Check if a string is a palindrome
  int is_palindrome = 1;
  for (int i = 0, j = length - 1; i < length / 2; i++, j--) {
    if (string[i] != string[j]) {
      is_palindrome = 0;
      break;
    }
  }

  if (is_palindrome) {
    printf("String is a palindrome\n");
  } else {
    printf("String is not a palindrome\n");
  }

  // Convert a string to uppercase
  for (int i = 0; i < length; i++) {
    string[i] = toupper(string[i]);
  }

  printf("String in uppercase: %s\n", string);

  // Convert a string to lowercase
  for (int i = 0; i < length; i++) {
    string[i] = tolower(string[i]);
  }

  printf("String in lowercase: %s\n", string);

  // Tokenize a string
  char *token = strtok(string, " ");
  while (token != NULL) {
    printf("Token: %s\n", token);
    token = strtok(NULL, " ");
  }

  free(new_string);
  return 0;
}