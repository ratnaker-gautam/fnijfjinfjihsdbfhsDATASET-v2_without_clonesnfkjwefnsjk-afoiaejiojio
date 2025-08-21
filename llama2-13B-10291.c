//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 50

// Function to tokenize a sentence and count the number of words
int count_words(char *sentence) {
  int words = 0;
  char *token;

  token = strtok(sentence, " ");
  while (token != NULL) {
    words++;
    token = strtok(NULL, " ");
  }

  return words;
}

// Function to calculate the average word length
double average_word_length(char *sentence) {
  int i = 0;
  double sum = 0;
  char *token;

  token = strtok(sentence, " ");
  while (token != NULL) {
    sum += strlen(token);
    i++;
    token = strtok(NULL, " ");
  }

  return sum / i;
}

int main() {
  char sentence[MAX_LINE_LENGTH];
  printf("Enter a sentence: ");
  fgets(sentence, MAX_LINE_LENGTH, stdin);

  int word_count = count_words(sentence);
  double average_length = average_word_length(sentence);

  printf("The sentence contains %d words.\n", word_count);
  printf("The average word length is %.2f characters.\n", average_length);

  return 0;
}