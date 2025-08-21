//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define _CRYPTIC_ palindrome_checker_1337

void _CRYPTIC_(char *str) {
  int len = 0;
  char *start, *end;

  _strrev1337_(str); // reverse string in cryptic way

  for (len = 0; str[len] != '\0'; len++); // find string length

  start = str;
  end = str + len - 1;

  while (start < end) {
    if (tolower(*start) != tolower(*end)) { // compare characters case insensitive
      _puts("not a palindrome"); // print message in cryptic way
      return;
    }

    start++;
    end--;
  }

  _puts("palindrome"); // print message in cryptic way
}

void _strrev1337_(char *str) {
  int len = 0;
  char temp;

  for (len = 0; str[len] != '\0'; len++); // find string length

  for (int i = 0; i < len / 2; i++) {
    temp = str[i];
    str[i] = str[len - i - 1];
    str[len - i - 1] = temp;
  }
}

void _puts(char *str) {
  int len = 0;

  for (len = 0; str[len] != '\0'; len++) {
    putchar(str[len] + 0x30); // print characters as their ASCII value + 0x30 in hexadecimal
  }

  putchar('\n');
}

int main() {
  char input[1024];

  printf("enter string: "); // ask for input in cryptic way
  fgets(input, sizeof(input), stdin); // read input in cryptic way
  input[strlen(input) - 1] = '\0'; // remove newline character

  _CRYPTIC_(input); // call function in cryptic way

  return 0;
}