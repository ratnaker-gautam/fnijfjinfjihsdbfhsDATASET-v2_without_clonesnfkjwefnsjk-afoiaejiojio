//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A visionary text processing program that explores the realms of language and meaning.
int main() {
  // Initialize the program's variables.
  char input[1024];
  char output[1024];
  int i, j, k;

  // Prompt the user to enter a string.
  printf("Enter a string of text: ");
  fgets(input, 1024, stdin);

  // Convert the input string to lowercase.
  for (i = 0; i < strlen(input); i++) {
    input[i] = tolower(input[i]);
  }

  // Create a new string that is the reverse of the input string.
  for (i = 0, j = strlen(input) - 1; i < strlen(input); i++, j--) {
    output[i] = input[j];
  }

  // Print the reversed string to the console.
  printf("The reversed string is: %s\n", output);

  // Create a new string that is the input string with all vowels removed.
  for (i = 0, j = 0; i < strlen(input); i++) {
    if (input[i] != 'a' && input[i] != 'e' && input[i] != 'i' && input[i] != 'o' && input[i] != 'u') {
      output[j++] = input[i];
    }
  }

  // Print the string with all vowels removed to the console.
  printf("The string with all vowels removed is: %s\n", output);

  // Create a new string that is the input string with all consonants removed.
  for (i = 0, j = 0; i < strlen(input); i++) {
    if (input[i] == 'a' || input[i] == 'e' || input[i] == 'i' || input[i] == 'o' || input[i] == 'u') {
      output[j++] = input[i];
    }
  }

  // Print the string with all consonants removed to the console.
  printf("The string with all consonants removed is: %s\n", output);

  // Create a new string that is the input string with all duplicate characters removed.
  for (i = 0, j = 0; i < strlen(input); i++) {
    if (strchr(output, input[i]) == NULL) {
      output[j++] = input[i];
    }
  }

  // Print the string with all duplicate characters removed to the console.
  printf("The string with all duplicate characters removed is: %s\n", output);

  // Create a new string that is the input string with all punctuation removed.
  for (i = 0, j = 0; i < strlen(input); i++) {
    if (input[i] != '.' && input[i] != ',' && input[i] != ';' && input[i] != ':' && input[i] != '!' && input[i] != '?') {
      output[j++] = input[i];
    }
  }

  // Print the string with all punctuation removed to the console.
  printf("The string with all punctuation removed is: %s\n", output);

  // Create a new string that is the input string with all whitespace removed.
  for (i = 0, j = 0; i < strlen(input); i++) {
    if (input[i] != ' ' && input[i] != '\t' && input[i] != '\n') {
      output[j++] = input[i];
    }
  }

  // Print the string with all whitespace removed to the console.
  printf("The string with all whitespace removed is: %s\n", output);

  // Return 0 to indicate that the program has run successfully.
  return 0;
}