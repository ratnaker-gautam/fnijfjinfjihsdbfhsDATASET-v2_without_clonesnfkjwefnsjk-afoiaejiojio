//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: light-weight
#include <stdio.h>
#include <string.h>

int main() {
  char str[] = "Hello, world!";

  // Print the length of the string
  printf("The length of the string is %d\n", strlen(str));

  // Print the first character of the string
  printf("The first character of the string is %c\n", str[0]);

  // Print the last character of the string
  printf("The last character of the string is %c\n", str[strlen(str) - 1]);

  // Print the string in reverse order
  for (int i = strlen(str) - 1; i >= 0; i--) {
    printf("%c", str[i]);
  }
  printf("\n");

  // Convert the string to uppercase
  for (int i = 0; i < strlen(str); i++) {
    str[i] = toupper(str[i]);
  }
  printf("The string in uppercase is %s\n", str);

  // Convert the string to lowercase
  for (int i = 0; i < strlen(str); i++) {
    str[i] = tolower(str[i]);
  }
  printf("The string in lowercase is %s\n", str);

  // Find the first occurrence of a character in the string
  char c = 'o';
  int index = strchr(str, c) - str;
  printf("The first occurrence of '%c' in the string is at index %d\n", c, index);

  // Find the last occurrence of a character in the string
  index = strrchr(str, c) - str;
  printf("The last occurrence of '%c' in the string is at index %d\n", c, index);

  // Replace all occurrences of a character in the string with another character
  char old_char = 'o';
  char new_char = 'a';
  for (int i = 0; i < strlen(str); i++) {
    if (str[i] == old_char) {
      str[i] = new_char;
    }
  }
  printf("The string with all occurrences of '%c' replaced with '%c' is %s\n", old_char, new_char, str);

  // Extract a substring from the string
  char substring[] = "world";
  char *ptr = strstr(str, substring);
  if (ptr != NULL) {
    printf("The substring '%s' is found in the string at index %d\n", substring, ptr - str);
  } else {
    printf("The substring '%s' is not found in the string\n", substring);
  }

  // Split the string into an array of substrings
  char *tokens[] = {",", " ", "."};
  char **ptrs[sizeof(tokens) / sizeof(char *)];
  int num_tokens = 0;
  for (int i = 0; i < sizeof(tokens) / sizeof(char *); i++) {
    ptrs[i] = strtok(str, tokens[i]);
    while (ptrs[i] != NULL) {
      num_tokens++;
      ptrs[i] = strtok(NULL, tokens[i]);
    }
  }
  printf("The string was split into %d tokens:\n", num_tokens);
  for (int i = 0; i < num_tokens; i++) {
    printf("Token %d: %s\n", i + 1, ptrs[i]);
  }

  return 0;
}