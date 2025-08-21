//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Define a string
  char str[] = "Hello, world!";

  // Print the length of the string
  printf("The length of the string is %lu\n", strlen(str));

  // Print the first character of the string
  printf("The first character of the string is '%c'\n", str[0]);

  // Print the last character of the string
  printf("The last character of the string is '%c'\n", str[strlen(str) - 1]);

  // Print the string in reverse order
  for (int i = strlen(str) - 1; i >= 0; i--) {
    printf("%c", str[i]);
  }
  printf("\n");

  // Concatenate two strings
  char str1[] = "Hello, ";
  char str2[] = "world!";
  char *new_str = strcat(str1, str2);
  printf("The concatenated string is %s\n", new_str);

  // Compare two strings
  char str3[] = "Hello, world!";
  int result = strcmp(str, str3);
  if (result == 0) {
    printf("The two strings are equal\n");
  } else if (result < 0) {
    printf("The first string is less than the second string\n");
  } else {
    printf("The first string is greater than the second string\n");
  }

  // Copy one string to another
  char str4[20];
  strcpy(str4, str);
  printf("The copied string is %s\n", str4);

  // Find the first occurrence of a character in a string
  char *p = strchr(str, 'o');
  if (p != NULL) {
    printf("The first occurrence of the character 'o' is at index %d\n", p - str);
  } else {
    printf("The character 'o' is not found in the string\n");
  }

  // Find the last occurrence of a character in a string
  char *q = strrchr(str, 'o');
  if (q != NULL) {
    printf("The last occurrence of the character 'o' is at index %d\n", q - str);
  } else {
    printf("The character 'o' is not found in the string\n");
  }

  // Split a string into tokens
  char *tokens = strtok(str, ", ");
  while (tokens != NULL) {
    printf("Token: %s\n", tokens);
    tokens = strtok(NULL, ", ");
  }

  // Convert a string to an integer
  int num = atoi("123");
  printf("The integer value of the string is %d\n", num);

  // Convert a string to a double
  double d = atof("3.14");
  printf("The double value of the string is %f\n", d);

  return 0;
}