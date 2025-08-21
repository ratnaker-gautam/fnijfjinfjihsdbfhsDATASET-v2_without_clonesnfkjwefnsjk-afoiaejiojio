//Code Llama-13B DATASET v1.0 Category: Text processing ; Style: complete
/*
* C Text Processing Example Program
*
* This program demonstrates how to perform various text processing operations
* in C, including tokenizing a string, converting a string to uppercase,
* and searching for a substring in a string.
*/

#include <stdio.h>
#include <string.h>

// Function to tokenize a string
void tokenize(char* str) {
  char* token;
  char* rest = str;

  while ((token = strtok(rest, " "))) {
    printf("%s\n", token);
    rest = NULL;
  }
}

// Function to convert a string to uppercase
void to_uppercase(char* str) {
  int i;

  for (i = 0; str[i]; i++) {
    str[i] = toupper(str[i]);
  }
}

// Function to search for a substring in a string
int search(char* str, char* substr) {
  int i, j;

  for (i = 0; str[i]; i++) {
    for (j = 0; substr[j]; j++) {
      if (str[i + j] != substr[j]) {
        break;
      }
    }

    if (substr[j] == '\0') {
      return i;
    }
  }

  return -1;
}

int main() {
  char str[] = "Hello World!";
  char substr[] = "World";

  // Tokenize the string
  tokenize(str);

  // Convert the string to uppercase
  to_uppercase(str);

  // Search for the substring in the string
  int index = search(str, substr);

  // Print the results
  printf("The substring '%s' was found at index %d\n", substr, index);

  return 0;
}