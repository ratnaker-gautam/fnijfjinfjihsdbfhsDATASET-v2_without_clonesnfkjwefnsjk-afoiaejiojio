//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  char str[] = "Hello, world!";
  char *p = str;
  int len = strlen(str);

  // Forward iteration
  printf("Forward iteration:\n");
  while (*p != '\0') {
    printf("%c", *p);
    p++;
  }
  printf("\n");

  // Reverse iteration
  printf("Reverse iteration:\n");
  while (p != str) {
    p--;
    printf("%c", *p);
  }
  printf("\n");

  // Palindrome check
  printf("Palindrome check:\n");
  int is_palindrome = 1;
  for (int i = 0; i < len / 2; i++) {
    if (str[i] != str[len - i - 1]) {
      is_palindrome = 0;
      break;
    }
  }
  if (is_palindrome) {
    printf("%s is a palindrome.\n", str);
  } else {
    printf("%s is not a palindrome.\n", str);
  }

  // String comparison
  printf("String comparison:\n");
  char str1[] = "Hello";
  char str2[] = "World";
  int result = strcmp(str1, str2);
  if (result == 0) {
    printf("The strings are equal.\n");
  } else if (result < 0) {
    printf("%s is less than %s.\n", str1, str2);
  } else {
    printf("%s is greater than %s.\n", str1, str2);
  }

  // String concatenation
  printf("String concatenation:\n");
  char str3[20];
  strcpy(str3, str1);
  strcat(str3, " ");
  strcat(str3, str2);
  printf("The concatenated string is: %s\n", str3);

  // String tokenization
  printf("String tokenization:\n");
  char str4[] = "This is a sample string.";
  char *token = strtok(str4, " ");
  while (token != NULL) {
    printf("%s\n", token);
    token = strtok(NULL, " ");
  }

  // String conversion
  printf("String conversion:\n");
  char str5[] = "123";
  int num = atoi(str5);
  printf("The converted number is: %d\n", num);

  // Dynamic string allocation
  printf("Dynamic string allocation:\n");
  char *str6 = (char *)malloc(sizeof(char) * 100);
  strcpy(str6, "This is a dynamically allocated string.");
  printf("The dynamically allocated string is: %s\n", str6);
  free(str6);

  return 0;
}