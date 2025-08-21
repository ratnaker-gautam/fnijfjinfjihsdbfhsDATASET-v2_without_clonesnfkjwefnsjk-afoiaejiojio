//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Define a string
  char *str = "Hello, world!";

  // Print the string
  printf("%s\n", str);

  // Get the length of the string
  int len = strlen(str);
  printf("The length of the string is %d\n", len);

  // Reverse the string
  char *reversed_str = malloc(len + 1);
  int i;
  for (i = 0; i < len; i++) {
    reversed_str[i] = str[len - i - 1];
  }
  reversed_str[len] = '\0';

  // Print the reversed string
  printf("The reversed string is %s\n", reversed_str);

  // Free the memory allocated for the reversed string
  free(reversed_str);

  // Concatenate two strings
  char *str1 = "Hello";
  char *str2 = " world!";
  char *concatenated_str = malloc(strlen(str1) + strlen(str2) + 1);
  strcpy(concatenated_str, str1);
  strcat(concatenated_str, str2);

  // Print the concatenated string
  printf("The concatenated string is %s\n", concatenated_str);

  // Free the memory allocated for the concatenated string
  free(concatenated_str);

  // Find a substring in a string
  char *substring = "world";
  char *found_substring = strstr(str, substring);

  // Print the found substring
  if (found_substring) {
    printf("The substring '%s' was found in the string '%s'\n", substring, str);
  } else {
    printf("The substring '%s' was not found in the string '%s'\n", substring, str);
  }

  // Replace a substring in a string
  char *new_substring = "universe";
  char *replaced_str = strstr(str, substring);
  if (replaced_str) {
    memcpy(replaced_str, new_substring, strlen(new_substring));
  }

  // Print the replaced string
  printf("The replaced string is %s\n", str);

  // Convert a string to uppercase
  char *upper_str = malloc(len + 1);
  for (i = 0; i < len; i++) {
    upper_str[i] = toupper(str[i]);
  }
  upper_str[len] = '\0';

  // Print the uppercase string
  printf("The uppercase string is %s\n", upper_str);

  // Free the memory allocated for the uppercase string
  free(upper_str);

  // Convert a string to lowercase
  char *lower_str = malloc(len + 1);
  for (i = 0; i < len; i++) {
    lower_str[i] = tolower(str[i]);
  }
  lower_str[len] = '\0';

  // Print the lowercase string
  printf("The lowercase string is %s\n", lower_str);

  // Free the memory allocated for the lowercase string
  free(lower_str);

  // Tokenize a string
  char *tokens = strtok(str, " ");
  while (tokens != NULL) {
    printf("Token: %s\n", tokens);
    tokens = strtok(NULL, " ");
  }

  return 0;
}