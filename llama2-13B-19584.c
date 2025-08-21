//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: excited
#include <stdio.h>
#include <string.h>

// Function to reverse a string
void reverse_string(char *str) {
  int i, j;
  char temp;

  for (i = 0; i < strlen(str); i++) {
    temp = str[i];
    str[i] = str[strlen(str) - i - 1];
    str[strlen(str) - i - 1] = temp;
  }
}

// Function to capitalize each word in a string
void capitalize_words(char *str) {
  int i, j;
  char word[100];

  for (i = 0; str[i] != '\0'; i++) {
    if (str[i] == ' ' || str[i] == '\t') {
      j = i;
      while (str[j] == ' ' || str[j] == '\t') {
        j++;
      }
      strcpy(word, &str[i]);
      word[0] = toupper(word[0]);
      strcpy(&str[i], word);
      i = j;
    }
  }
}

int main() {
  char str[100];

  // Ask the user for a string
  printf("Enter a string: ");
  fgets(str, 100, stdin);

  // Reverse the string
  reverse_string(str);

  // Capitalize each word in the string
  capitalize_words(str);

  // Print the resulting string
  printf("The capitalized and reversed string is: %s\n", str);

  return 0;
}