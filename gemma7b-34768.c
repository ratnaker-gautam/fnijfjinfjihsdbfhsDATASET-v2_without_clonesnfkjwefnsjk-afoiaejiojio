//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_NAME_LEN 255

int main() {
  char name[MAX_NAME_LEN];
  int name_len;

  printf("Enter your name: ");
  name_len = getline(name, MAX_NAME_LEN, stdin);

  // Sanitize the input
  name_len = sanitize_name(name, name_len);

  // Print the sanitized name
  printf("Sanitized name: %s\n", name);

  return 0;
}

int sanitize_name(char *name, int name_len) {
  // Remove all non-alphabetic characters
  name_len = remove_non_alphabetic_characters(name, name_len);

  // Convert all uppercase letters to lowercase
  name_len = convert_uppercase_to_lowercase(name, name_len);

  // Trim leading and trailing whitespace
  name_len = trim_whitespace(name, name_len);

  return name_len;
}

int remove_non_alphabetic_characters(char *name, int name_len) {
  int i = 0;
  char *p = name;

  for (i = 0; i < name_len; i++) {
    if (!isalnum(name[i])) {
      name[i] = '\0';
    }
  }

  return strcspn(p, "abcdefghijklmnopqrst") + 1;
}

int convert_uppercase_to_lowercase(char *name, int name_len) {
  int i = 0;

  for (i = 0; i < name_len; i++) {
    if (isupper(name[i])) {
      name[i] = tolower(name[i]);
    }
  }

  return name_len;
}

int trim_whitespace(char *name, int name_len) {
  int i = 0;
  int j = name_len - 1;

  // Trim leading whitespace
  while (i < name_len && isspace(name[i])) {
    name[i] = '\0';
    i++;
  }

  // Trim trailing whitespace
  while (j >= 0 && isspace(name[j])) {
    name[j] = '\0';
    j--;
  }

  return strcspn(name, " ") + 1;
}