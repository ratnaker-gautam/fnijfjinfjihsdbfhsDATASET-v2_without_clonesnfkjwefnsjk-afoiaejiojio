//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

// Retro-style string manipulation functions

void reverse_string(char* str) {
  int i, j;
  char temp;

  for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
    temp = str[i];
    str[i] = str[j];
    str[j] = temp;
  }
}

void uppercase_string(char* str) {
  int i;

  for (i = 0; str[i] != '\0'; i++) {
    str[i] = toupper(str[i]);
  }
}

void lowercase_string(char* str) {
  int i;

  for (i = 0; str[i] != '\0'; i++) {
    str[i] = tolower(str[i]);
  }
}

void replace_string(char* str, char old_char, char new_char) {
  int i;

  for (i = 0; str[i] != '\0'; i++) {
    if (str[i] == old_char) {
      str[i] = new_char;
    }
  }
}

int main() {
  char str[] = "Hello, World!";

  // Retro-style string manipulation examples

  reverse_string(str);
  printf("Reversed string: %s\n", str);

  uppercase_string(str);
  printf("Uppercase string: %s\n", str);

  lowercase_string(str);
  printf("Lowercase string: %s\n", str);

  replace_string(str, 'e', 'E');
  printf("String with 'e' replaced: %s\n", str);

  return 0;
}