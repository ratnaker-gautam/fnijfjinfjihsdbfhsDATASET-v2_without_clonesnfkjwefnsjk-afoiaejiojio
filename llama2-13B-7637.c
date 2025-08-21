//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define a function to reverse a string
void reverse_string(char *str) {
  char *end = str + strlen(str) - 1;
  char *begin = end;

  while (end > begin) {
    *begin++ = *end++;
  }
}

// Define a function to capitalize the first letter of a string
void capitalize_first_letter(char *str) {
  char *first_char = str;
  *first_char = toupper(*first_char);
}

// Define a function to print a string in a zigzag pattern
void print_zigzag(char *str) {
  int i = 0;
  char current_char;

  while ((current_char = *str++) != '\0') {
    if (i % 2 == 0) {
      printf("%c", current_char);
    } else {
      printf("%c\t", current_char);
      i++;
    }
  }
}

int main() {
  char str[50];

  // Ask the user for a string
  printf("Enter a string: ");
  fgets(str, 50, stdin);

  // Reverse the string
  reverse_string(str);

  // Capitalize the first letter
  capitalize_first_letter(str);

  // Print the string in a zigzag pattern
  print_zigzag(str);

  return 0;
}