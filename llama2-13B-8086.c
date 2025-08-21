//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

// Function to reverse a string
void reverse_string(char *str) {
  int i, j;
  char temp;

  for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
    temp = str[i];
    str[i] = str[j];
    str[j] = temp;
  }
}

// Function to capitalize the first letter of a string
void capitalize_first(char *str) {
  if (str[0] == 'a' || str[0] == 'A') {
    str[0] = str[0] - 'a' + 'A';
  }
}

// Function to remove duplicates from a string
void remove_duplicates(char *str) {
  int i, j;
  char temp;

  for (i = 0, j = 0; i < strlen(str); i++) {
    if (str[i] != str[j]) {
      str[j] = str[i];
      j++;
    }
  }
  str[j] = '\0';
}

int main() {
  char str[MAX_LENGTH];

  // Ask the user for a string
  printf("Enter a string: ");
  fgets(str, MAX_LENGTH, stdin);

  // Reverse the string
  reverse_string(str);

  // Capitalize the first letter
  capitalize_first(str);

  // Remove duplicates
  remove_duplicates(str);

  // Print the resulting string
  printf("The resulting string is: %s\n", str);

  return 0;
}