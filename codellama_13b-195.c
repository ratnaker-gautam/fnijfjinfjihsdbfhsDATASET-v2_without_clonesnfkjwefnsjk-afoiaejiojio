//Code Llama-13B DATASET v1.0 Category: String manipulation ; Style: unmistakable
// C String manipulation example program

#include <stdio.h>
#include <string.h>

int main() {
  char str1[] = "Hello";
  char str2[] = "World";
  char str3[100];

  // Concatenate two strings
  strcpy(str3, str1);
  strcat(str3, str2);
  printf("Concatenated string: %s\n", str3);

  // Find the length of a string
  int len = strlen(str3);
  printf("Length of string: %d\n", len);

  // Find the first occurrence of a character in a string
  char ch = 'l';
  char *p = strchr(str3, ch);
  if (p != NULL) {
    printf("First occurrence of 'l' in string: %d\n", p - str3);
  } else {
    printf("Character '%c' not found in string.\n", ch);
  }

  // Replace all occurrences of a character in a string
  ch = 'o';
  char repl = 'O';
  char *q = strchr(str3, ch);
  while (q != NULL) {
    *q = repl;
    q = strchr(q + 1, ch);
  }
  printf("String with all 'o' replaced with 'O': %s\n", str3);

  // Reverse a string
  char rev[100];
  int i, j;
  for (i = 0, j = strlen(str3) - 1; i < j; i++, j--) {
    rev[i] = str3[j];
    rev[j] = str3[i];
  }
  rev[j] = '\0';
  printf("Reversed string: %s\n", rev);

  return 0;
}