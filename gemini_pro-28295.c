//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1000

int main() {
  char text[MAX_LEN];
  char summary[MAX_LEN / 5];

  printf("Enter the text to be summarized: ");
  fgets(text, MAX_LEN, stdin);

  // Remove punctuation and stop words
  char *ptr = text;
  while (*ptr != '\0') {
    if (ispunct(*ptr) || isalpha(*ptr) == 0) {
      *ptr = ' ';
    }
    ptr++;
  }

  // Tokenize the text
  char *tokens[MAX_LEN / 2];
  int num_tokens = 0;
  ptr = strtok(text, " ");
  while (ptr != NULL) {
    tokens[num_tokens++] = ptr;
    ptr = strtok(NULL, " ");
  }

  // Calculate the frequency of each token
  int frequencies[MAX_LEN / 2];
  for (int i = 0; i < num_tokens; i++) {
    frequencies[i] = 0;
    for (int j = 0; j < num_tokens; j++) {
      if (strcmp(tokens[i], tokens[j]) == 0) {
        frequencies[i]++;
      }
    }
  }

  // Sort the tokens by frequency
  for (int i = 0; i < num_tokens; i++) {
    for (int j = i + 1; j < num_tokens; j++) {
      if (frequencies[i] < frequencies[j]) {
        int temp = frequencies[i];
        frequencies[i] = frequencies[j];
        frequencies[j] = temp;
        char *temp2 = tokens[i];
        tokens[i] = tokens[j];
        tokens[j] = temp2;
      }
    }
  }

  // Create the summary
  int num_sentences = 0;
  ptr = text;
  while (*ptr != '\0' && num_sentences < 3) {
    if (*ptr == '.') {
      num_sentences++;
      ptr++;
      while (*ptr == ' ') {
        ptr++;
      }
      if (*ptr != '\0') {
        strcat(summary, ptr);
        strcat(summary, " ");
      }
    }
    ptr++;
  }

  // Print the summary
  printf("Summary: %s", summary);

  return 0;
}