//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WORD_LEN 20
#define MAX_LINE_LEN 100

// Function to count words in a given string
int wordCount(char *str) {
  int word_count = 0;
  char *token;

  // Tokenize the input string into words
  while ((token = strtok(str, " ")) != NULL) {
    // Check if the token is a word or not
    if (isalpha(token[0]) && token[1] != '\0') {
      word_count++;
    }
  }

  return word_count;
}

// Function to count lines in a given string
int lineCount(char *str) {
  int line_count = 0;
  char *token;

  // Tokenize the input string into lines
  while ((token = strtok(str, "\n")) != NULL) {
    if (token[0] != '\0') {
      line_count++;
    }
  }

  return line_count;
}

int main() {
  char input[MAX_LINE_LEN];
  char *p;
  int word_count, line_count;

  // Get the input string from the user
  printf("Enter a string: ");
  fgets(input, MAX_LINE_LEN, stdin);

  // Count the words in the input string
  word_count = wordCount(input);
  printf("There are %d words in the input string.\n", word_count);

  // Count the lines in the input string
  line_count = lineCount(input);
  printf("There are %d lines in the input string.\n", line_count);

  // Print the average word length
  int avg_word_len = (word_count > 0) ? (word_count / (float)strcspn(input, " ")) : 0;
  printf("The average word length is %f characters.\n", avg_word_len);

  // Print the standard deviation of word lengths
  float std_dev = (word_count > 0) ? (sqrt(avg_word_len * (word_count - avg_word_len * avg_word_len / 100))) : 0;
  printf("The standard deviation of word lengths is %f characters.\n", std_dev);

  // Print the most common word
  int max_count = 0;
  char *max_word = NULL;
  for (p = input; *p != '\0'; p++) {
    if (isalpha(*p) && *p != ' ' && *p != '\n') {
      int count = 1;
      for (int i = 1; i < word_count; i++) {
        if (strchr(input, *p) != NULL) {
          count++;
        }
      }
      if (count > max_count) {
        max_count = count;
        max_word = p;
      }
    }
  }
  printf("The most common word is %s, which appears %d times.\n", max_word, max_count);

  return 0;
}