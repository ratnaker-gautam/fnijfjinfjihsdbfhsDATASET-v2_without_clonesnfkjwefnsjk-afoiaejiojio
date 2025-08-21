//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SENTENCES 100
#define MAX_WORD_LEN 50

int main() {
  char input[MAX_SENTENCES][MAX_WORD_LEN];
  int sentence_count = 0;
  char summary[MAX_SENTENCES][MAX_WORD_LEN];
  int summary_count = 0;

  // Get input from user
  printf("Enter text to be summarized: ");
  fgets(input, MAX_SENTENCES, stdin);
  sentence_count = count_sentences(input);

  // Remove punctuation and convert to lowercase
  char *p = input;
  while (*p != '\0') {
    if (*p == '.' || *p == '!' || *p == '?') {
      *p = ' ';
    } else if (*p >= 'A' && *p <= 'Z') {
      *p = *p + 'a' - 'A';
    }
    p++;
  }

  // Tokenize input
  char *token = strtok(input, " ");
  while (token != NULL) {
    // Check if word is a stop word
    if (is_stop_word(token)) {
      // Add word to summary
      strcpy(summary[summary_count], token);
      summary_count++;
    }
    token = strtok(NULL, " ");
  }

  // Print summary
  printf("Summary: ");
  for (int i = 0; i < summary_count; i++) {
    printf("%s ", summary[i]);
  }
  printf("\n");

  return 0;
}

int count_sentences(char *input) {
  int count = 0;
  char *p = input;
  while (*p != '\0') {
    if (*p == '.') {
      count++;
    }
    p++;
  }
  return count;
}

int is_stop_word(char *word) {
  char *stop_words[] = {"the", "and", "a", "to", "of", "in", "is", "on", "at", "it"};
  int i;
  for (i = 0; i < 10; i++) {
    if (strcmp(word, stop_words[i]) == 0) {
      return 1;
    }
  }
  return 0;
}