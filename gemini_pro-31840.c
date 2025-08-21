//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Tokenizes the input text into an array of strings.
char **tokenize(char *text) {
  char **tokens = malloc(sizeof(char *) * 100);
  int num_tokens = 0;

  char *token = strtok(text, " ");
  while (token != NULL) {
    tokens[num_tokens++] = token;
    token = strtok(NULL, " ");
  }

  return tokens;
}

// Calculates the frequency of each word in the input text.
int *calculate_frequencies(char **tokens) {
  int *frequencies = malloc(sizeof(int) * 100);
  memset(frequencies, 0, sizeof(int) * 100);

  for (int i = 0; i < 100; i++) {
    if (tokens[i] != NULL) {
      frequencies[i] = 1;
      for (int j = i + 1; j < 100; j++) {
        if (tokens[j] != NULL && strcmp(tokens[i], tokens[j]) == 0) {
          frequencies[i]++;
          tokens[j] = NULL;
        }
      }
    }
  }

  return frequencies;
}

// Sorts the words in the input text by their frequency.
void sort_words(char **tokens, int *frequencies) {
  for (int i = 0; i < 100; i++) {
    for (int j = i + 1; j < 100; j++) {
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
}

// Generates a summary of the input text.
char *summarize(char *text) {
  char **tokens = tokenize(text);
  int *frequencies = calculate_frequencies(tokens);
  sort_words(tokens, frequencies);

  char *summary = malloc(sizeof(char) * 1000);
  strcpy(summary, "");

  for (int i = 0; i < 100; i++) {
    if (tokens[i] != NULL) {
      strcat(summary, tokens[i]);
      strcat(summary, " ");
    }
  }

  free(tokens);
  free(frequencies);

  return summary;
}

// Main function.
int main() {
  char *text = "This is a sample text that we are going to summarize.";
  char *summary = summarize(text);

  printf("Summary: %s\n", summary);

  free(summary);

  return 0;
}