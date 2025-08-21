//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: invasive
#include <stdio.h>
#include <string.h>

int main() {
  char str[] = "This is a sample string.";
  char *p = str;

  // Print the original string
  printf("Original string: %s\n", str);

  // Iterate through the string and convert all lowercase characters to uppercase
  while (*p != '\0') {
    if (*p >= 'a' && *p <= 'z') {
      *p -= 32;
    }
    p++;
  }

  // Print the modified string
  printf("Modified string: %s\n", str);

  // Iterate through the string and reverse it
  int len = strlen(str);
  for (int i = 0; i < len / 2; i++) {
    char temp = str[i];
    str[i] = str[len - i - 1];
    str[len - i - 1] = temp;
  }

  // Print the reversed string
  printf("Reversed string: %s\n", str);

  // Iterate through the string and remove all vowels
  p = str;
  while (*p != '\0') {
    if (*p == 'A' || *p == 'E' || *p == 'I' || *p == 'O' || *p == 'U' ||
        *p == 'a' || *p == 'e' || *p == 'i' || *p == 'o' || *p == 'u') {
      strcpy(p, p + 1);
      p--;
    }
    p++;
  }

  // Print the string with vowels removed
  printf("String with vowels removed: %s\n", str);

  // Iterate through the string and replace all spaces with underscores
  p = str;
  while (*p != '\0') {
    if (*p == ' ') {
      *p = '_';
    }
    p++;
  }

  // Print the string with spaces replaced by underscores
  printf("String with spaces replaced by underscores: %s\n", str);

  return 0;
}