//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char str[] = "Hello, world!";
  char *p;

  printf("The original string is: %s\n", str);

  // Reverse the string
  int len = strlen(str);
  for (int i = 0; i < len / 2; i++) {
    char temp = str[i];
    str[i] = str[len - i - 1];
    str[len - i - 1] = temp;
  }

  // Print the reversed string
  printf("The reversed string is: %s\n", str);

  // Replace all occurrences of a character with another character
  char find = 'l';
  char replace = 'x';
  for (int i = 0; i < len; i++) {
    if (str[i] == find) {
      str[i] = replace;
    }
  }

  // Print the modified string
  printf("The modified string is: %s\n", str);

  // Find the first occurrence of a substring
  char *substr = "world";
  p = strstr(str, substr);
  if (p != NULL) {
    printf("The substring \"%s\" was found at position %d\n", substr, p - str);
  } else {
    printf("The substring \"%s\" was not found\n", substr);
  }

  // Convert the string to uppercase
  for (int i = 0; i < len; i++) {
    str[i] = toupper(str[i]);
  }

  // Print the uppercase string
  printf("The uppercase string is: %s\n", str);

  // Convert the string to lowercase
  for (int i = 0; i < len; i++) {
    str[i] = tolower(str[i]);
  }

  // Print the lowercase string
  printf("The lowercase string is: %s\n", str);

  return 0;
}