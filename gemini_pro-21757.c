//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Define a string.
  char str[] = "Hello, world!";

  // Print the original string.
  printf("Original string: %s\n", str);

  // Convert the string to lowercase.
  for (int i = 0; str[i] != '\0'; i++) {
    str[i] = tolower(str[i]);
  }

  // Print the lowercase string.
  printf("Lowercase string: %s\n", str);

  // Convert the string to uppercase.
  for (int i = 0; str[i] != '\0'; i++) {
    str[i] = toupper(str[i]);
  }

  // Print the uppercase string.
  printf("Uppercase string: %s\n", str);

  // Reverse the string.
  int length = strlen(str);
  for (int i = 0; i < length / 2; i++) {
    char temp = str[i];
    str[i] = str[length - i - 1];
    str[length - i - 1] = temp;
  }

  // Print the reversed string.
  printf("Reversed string: %s\n", str);

  // Remove all spaces from the string.
  int j = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] != ' ') {
      str[j++] = str[i];
    }
  }
  str[j] = '\0';

  // Print the string with no spaces.
  printf("String with no spaces: %s\n", str);

  // Remove all punctuation from the string.
  int k = 0;
  for (int i = 0; str[i] != '\0'; i++) {
    if (!ispunct(str[i])) {
      str[k++] = str[i];
    }
  }
  str[k] = '\0';

  // Print the string with no punctuation.
  printf("String with no punctuation: %s\n", str);

  // Extract a substring from the string.
  char *substring = strstr(str, "world");

  // Print the substring.
  printf("Substring: %s\n", substring);

  // Replace a substring in the string.
  char *new_substring = "universe";
  char *ptr = strstr(str, "world");
  if (ptr != NULL) {
    strcpy(ptr, new_substring);
  }

  // Print the string with the replaced substring.
  printf("String with replaced substring: %s\n", str);

  // Concatenate two strings.
  char str2[] = "!";
  strcat(str, str2);

  // Print the concatenated string.
  printf("Concatenated string: %s\n", str);

  return 0;
}