//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: calm
/*
 * Spam Detection System Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function to check if a word is a stop word
int is_stop_word(char *word) {
  char *stop_words[] = {"a", "and", "are", "as", "at", "be", "but", "by", "for", "if", "in", "is", "it", "no", "not", "of", "on", "or", "that", "the", "to", "was", "what", "when", "where", "who", "will", "with"};
  int i;
  for (i = 0; i < sizeof(stop_words) / sizeof(char *); i++) {
    if (strcmp(word, stop_words[i]) == 0) {
      return 1;
    }
  }
  return 0;
}

// Function to count the number of words in a sentence
int count_words(char *sentence) {
  int count = 0;
  char *word = strtok(sentence, " ");
  while (word != NULL) {
    if (!is_stop_word(word)) {
      count++;
    }
    word = strtok(NULL, " ");
  }
  return count;
}

// Function to check if a sentence is a spam message
int is_spam(char *sentence) {
  int num_words = count_words(sentence);
  if (num_words > 10) {
    return 1;
  }
  return 0;
}

int main() {
  char sentence[MAX_LINE_LENGTH];
  while (1) {
    printf("Enter a sentence: ");
    fgets(sentence, MAX_LINE_LENGTH, stdin);
    if (is_spam(sentence)) {
      printf("Spam message detected!\n");
    } else {
      printf("Human message detected.\n");
    }
  }
  return 0;
}