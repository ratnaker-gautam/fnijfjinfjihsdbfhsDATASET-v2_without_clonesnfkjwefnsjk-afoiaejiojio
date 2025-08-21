//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: excited
#include <stdio.h>
#include <string.h>

#define MAX_STR_LEN 100

int main() {
  char str[MAX_STR_LEN];
  gets(str);  // Ask user for a string, but DON'T forget to validate input!

  // 1. Uppercase the string
  printf("Original string: %s\n", str);
  for (int i = 0; str[i] != '\0'; i++) {
    str[i] = toupper(str[i]);
  }
  printf("Uppercase string: %s\n", str);

  // 2. Lowercase the string
  printf("Original string: %s\n", str);
  for (int i = 0; str[i] != '\0'; i++) {
    str[i] = tolower(str[i]);
  }
  printf("Lowercase string: %s\n", str);

  // 3. Reverse the string
  printf("Original string: %s\n", str);
  reverse(str);
  printf("Reversed string: %s\n", str);

  // 4. Remove duplicates
  printf("Original string: %s\n", str);
  remove_dups(str);
  printf("Unique string: %s\n", str);

  // 5. Replace all occurrences
  char replace_str[] = "Hello, world!";
  printf("Original string: %s\n", str);
  replace_all(str, replace_str);
  printf("Replaced string: %s\n", str);

  return 0;
}

void reverse(char str[]) {
  int i, j;
  char temp;

  for (i = 0; str[i] != '\0'; i++) {
    j = strlen(str) - i - 1;
    temp = str[i];
    str[i] = str[j];
    str[j] = temp;
  }
}

void remove_dups(char str[]) {
  int i, j;
  char temp;

  for (i = 0; str[i] != '\0'; i++) {
    if (str[i] == str[j]) {
      j++;
      continue;
    }
    str[j] = str[i];
    j++;
  }
  str[j] = '\0';
}

void replace_all(char str [], char replace_str[]) {
  int i, j;
  char temp;

  for (i = 0; str[i] != '\0'; i++) {
    j = strcspn(str, replace_str);
    temp = str[i];
    str[i] = replace_str[0];
    str += j;
    i++;
  }
}