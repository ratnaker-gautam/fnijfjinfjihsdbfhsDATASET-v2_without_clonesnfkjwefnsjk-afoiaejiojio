//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Define a string.
  char str[] = "Hello, world!";

  // Get the length of the string.
  int len = strlen(str);

  // Print the string.
  printf("Original string: %s\n", str);

  // Reverse the string.
  for (int i = 0; i < len / 2; i++) {
    char temp = str[i];
    str[i] = str[len - i - 1];
    str[len - i - 1] = temp;
  }

  // Print the reversed string.
  printf("Reversed string: %s\n", str);

  // Convert the string to uppercase.
  for (int i = 0; i < len; i++) {
    str[i] = toupper(str[i]);
  }

  // Print the uppercase string.
  printf("Uppercase string: %s\n", str);

  // Convert the string to lowercase.
  for (int i = 0; i < len; i++) {
    str[i] = tolower(str[i]);
  }

  // Print the lowercase string.
  printf("Lowercase string: %s\n", str);

  // Find the first occurrence of a character in the string.
  char ch = 'l';
  int index = strchr(str, ch) - str;

  // Print the index of the first occurrence of the character.
  printf("Index of the first occurrence of '%c': %d\n", ch, index);

  // Find the last occurrence of a character in the string.
  index = strrchr(str, ch) - str;

  // Print the index of the last occurrence of the character.
  printf("Index of the last occurrence of '%c': %d\n", ch, index);

  // Find the first occurrence of a substring in the string.
  char substring[] = "world";
  char *ptr = strstr(str, substring);

  // Print the index of the first occurrence of the substring.
  if (ptr != NULL) {
    index = ptr - str;
    printf("Index of the first occurrence of '%s': %d\n", substring, index);
  } else {
    printf("Substring '%s' not found in the string.\n", substring);
  }

  // Find the last occurrence of a substring in the string.
  ptr = strstr(str, substring);

  // Print the index of the last occurrence of the substring.
  if (ptr != NULL) {
    index = ptr - str;
    printf("Index of the last occurrence of '%s': %d\n", substring, index);
  } else {
    printf("Substring '%s' not found in the string.\n", substring);
  }

  // Replace all occurrences of a character in the string.
  char old_ch = 'l';
  char new_ch = 'L';
  for (int i = 0; i < len; i++) {
    if (str[i] == old_ch) {
      str[i] = new_ch;
    }
  }

  // Print the string with all occurrences of the character replaced.
  printf("String with all occurrences of '%c' replaced with '%c': %s\n", old_ch, new_ch, str);

  // Replace all occurrences of a substring in the string.
  char old_substring[] = "world";
  char new_substring[] = "World";
  char *ptr1 = strstr(str, old_substring);

  // Replace all occurrences of the substring.
  while (ptr1 != NULL) {
    memcpy(ptr1, new_substring, strlen(new_substring));
    ptr1 = strstr(ptr1 + strlen(new_substring), old_substring);
  }

  // Print the string with all occurrences of the substring replaced.
  printf("String with all occurrences of '%s' replaced with '%s': %s\n", old_substring, new_substring, str);

  return 0;
}