//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
  // Define a string
  char str[] = "Hello, world!";

  // Print the original string
  printf("Original string: %s\n", str);

  // Get the length of the string
  int len = strlen(str);

  // Reverse the string
  for (int i = 0; i < len / 2; i++) {
    char temp = str[i];
    str[i] = str[len - i - 1];
    str[len - i - 1] = temp;
  }

  // Print the reversed string
  printf("Reversed string: %s\n", str);

  // Convert the string to uppercase
  for (int i = 0; i < len; i++) {
    str[i] = toupper(str[i]);
  }

  // Print the uppercase string
  printf("Uppercase string: %s\n", str);

  // Convert the string to lowercase
  for (int i = 0; i < len; i++) {
    str[i] = tolower(str[i]);
  }

  // Print the lowercase string
  printf("Lowercase string: %s\n", str);

  // Get a substring from the string
  char substring[5];
  strncpy(substring, str, 4);
  substring[4] = '\0';

  // Print the substring
  printf("Substring: %s\n", substring);

  // Concatenate two strings
  char str2[] = "Goodbye, world!";
  char *newStr = strcat(str, str2);

  // Print the concatenated string
  printf("Concatenated string: %s\n", newStr);

  // Compare two strings
  int result = strcmp(str, str2);

  // Print the result of the comparison
  if (result == 0) {
    printf("The strings are equal.\n");
  } else if (result < 0) {
    printf("The first string is less than the second string.\n");
  } else {
    printf("The first string is greater than the second string.\n");
  }

  // Find a character in a string
  char ch = 'o';
  char *ptr = strchr(str, ch);

  // Print the position of the character
  if (ptr != NULL) {
    printf("The character '%c' is found at position %d.\n", ch, ptr - str);
  } else {
    printf("The character '%c' is not found.\n", ch);
  }

  // Replace a character in a string
  char oldChar = 'e';
  char newChar = 'a';
  for (int i = 0; i < len; i++) {
    if (str[i] == oldChar) {
      str[i] = newChar;
    }
  }

  // Print the replaced string
  printf("Replaced string: %s\n", str);

  // Split a string into an array of strings
  char *array[3];
  char *token = strtok(str, " ");
  int i = 0;
  while (token != NULL) {
    array[i++] = token;
    token = strtok(NULL, " ");
  }

  // Print the array of strings
  for (int j = 0; j < i; j++) {
    printf("array[%d]: %s\n", j, array[j]);
  }

  // Free the memory allocated for the new string
  free(newStr);

  return 0;
}