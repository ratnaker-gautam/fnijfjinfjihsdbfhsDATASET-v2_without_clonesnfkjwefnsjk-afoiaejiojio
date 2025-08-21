//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char *str1 = "This is a string literal.";
  char *str2 = "This is another string literal.";

  // Concatenate the two strings.
  char *str3 = malloc(strlen(str1) + strlen(str2) + 1);
  strcpy(str3, str1);
  strcat(str3, str2);

  // Print the concatenated string.
  printf("The concatenated string is: %s\n", str3);

  // Free the memory allocated for the concatenated string.
  free(str3);

  // Reverse the first string.
  int len = strlen(str1);
  for (int i = 0; i < len / 2; i++) {
    char temp = str1[i];
    str1[i] = str1[len - i - 1];
    str1[len - i - 1] = temp;
  }

  // Print the reversed string.
  printf("The reversed string is: %s\n", str1);

  // Compare the two strings.
  int cmp = strcmp(str1, str2);
  if (cmp == 0) {
    printf("The two strings are equal.\n");
  } else if (cmp < 0) {
    printf("The first string is less than the second string.\n");
  } else {
    printf("The first string is greater than the second string.\n");
  }

  // Find the first occurrence of the substring "string" in the first string.
  char *ptr = strstr(str1, "string");
  if (ptr == NULL) {
    printf("The substring \"string\" was not found in the first string.\n");
  } else {
    printf("The substring \"string\" was found in the first string at index %ld.\n", ptr - str1);
  }

  // Find the last occurrence of the character 's' in the first string.
  char *last_s = strrchr(str1, 's');
  if (last_s == NULL) {
    printf("The character 's' was not found in the first string.\n");
  } else {
    printf("The last occurrence of the character 's' in the first string is at index %ld.\n", last_s - str1);
  }

  // Convert the first string to uppercase.
  for (int i = 0; i < len; i++) {
    str1[i] = toupper(str1[i]);
  }

  // Print the uppercase string.
  printf("The uppercase string is: %s\n", str1);

  // Convert the first string to lowercase.
  for (int i = 0; i < len; i++) {
    str1[i] = tolower(str1[i]);
  }

  // Print the lowercase string.
  printf("The lowercase string is: %s\n", str1);

  // Tokenize the first string on the delimiter ' '.
  char *tokens[10];
  int num_tokens = 0;
  char *token = strtok(str1, " ");
  while (token != NULL) {
    tokens[num_tokens++] = token;
    token = strtok(NULL, " ");
  }

  // Print the tokens.
  for (int i = 0; i < num_tokens; i++) {
    printf("Token %d: %s\n", i + 1, tokens[i]);
  }

  return 0;
}