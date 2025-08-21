//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: recursive
#include <stdio.h>
#include <string.h>

// Recursive function to reverse a string
void reverse_string(char *str) {
  if (*str == '\0') {
    return;
  }

  // Recursively reverse the remaining characters
  reverse_string(str + 1);

  // Swap the first and last characters
  char temp = *str;
  *str = *(str + strlen(str) - 1);
  *(str + strlen(str) - 1) = temp;
}

// Recursive function to find and replace all occurrences of a substring
void replace_substring(char *haystack, char *needle, char *replacement) {
  if (*haystack == '\0') {
    return;
  }

  // Check if the current character is the start of the needle
  if (*haystack == *needle) {
    // Recursively search for the end of the needle
    char *end = strchr(haystack + 1, *needle);

    // If the end is found, replace the needle with the replacement
    if (end != NULL) {
      size_t len = end - haystack;
      memmove(haystack, haystack + len, strlen(haystack + len) + 1);
      strcat(haystack, replacement);
      haystack += len;
    }

    // If the end is not found, search the rest of the haystack
    else {
      replace_substring(haystack + 1, needle, replacement);
    }
  }
}

int main() {
  char str[] = "The quick brown fox jumps over the lazy dog";

  // Reverse the string
  reverse_string(str);

  // Find and replace all occurrences of "lazy" with "hardworking"
  replace_substring(str, "lazy", "hardworking");

  printf("%s\n", str);

  return 0;
}