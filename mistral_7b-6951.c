//MISTRAL-7B DATASET v1.0 Category: String manipulation ; Style: Alan Turing
#include <stdio.h>
#include <string.h>

#define MAX_SIZE 100

void reverse(char *str, int start, int end) {
  char temp;
  while (start < end) {
    temp = str[start];
    str[start] = str[end];
    str[end] = temp;
    start++;
    end--;
  }
}

int main() {
  char input[MAX_SIZE];
  int len;
  int i;

  printf("Enter a string: ");
  fgets(input, sizeof(input), stdin);
  len = strlen(input);

  // Reverse the string
  reverse(input, 0, len - 1);

  // Print the reversed string
  printf("Reversed string: %s\n", input);

  // Find the first occurrence of a substring
  char substring[10] = "world";
  int pos = strstr(input, substring) - input;

  // Print the position of the substring
  printf("Position of substring: %d\n", pos);

  // Remove the substring from the string
  for (i = pos; i < len + pos; i++) {
    if (i < len + pos - len || i > len + pos) {
      putchar(input[i]);
    }
  }
  putchar('\n');

  // Concatenate two strings
  char str1[10] = "Hello, ";
  char str2[10] = "world!";
  int size1 = strlen(str1);
  int size2 = strlen(str2);
  char result[MAX_SIZE];

  strncpy(result, str1, size1 + size2 + 1);
  strncat(result, str2, size2 + 1);

  // Print the concatenated string
  printf("Concatenated string: %s\n", result);

  return 0;
}