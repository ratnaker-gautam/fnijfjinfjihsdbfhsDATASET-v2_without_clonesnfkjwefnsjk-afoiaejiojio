//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define WORD_COUNT_MAX 1000

// Declare a global variable to store the word count
int word_count = 0;

// Function to count words in a given string
void count_words(char *str) {
  char *ptr, *token;

  // Tokenize the input string
  ptr = str;
  while ((token = strtok(ptr, " \t\n")) != NULL) {
    // Increment the word count for each token
    word_count++;

    // Check if the word count has reached the maximum limit
    if (word_count >= WORD_COUNT_MAX) {
      // If the word count has reached the maximum limit,
      // print a warning message and exit the program
      printf("Word count exceeds maximum limit of %d\n", WORD_COUNT_MAX);
      exit(1);
    }

    // Move to the next token
    ptr = token;
  }
}

int main() {
  // Declare a string to store the input text
  char input[100];

  // Print a prompt to the user
  printf("Enter a sentence or phrase: ");

  // Read the input from the user
  fgets(input, 100, stdin);

  // Count the words in the input string
  count_words(input);

  // Print the word count to the user
  printf("Word count: %d\n", word_count);

  // Wait for the user to press a key before exiting
  system("pause");

  return 0;
}