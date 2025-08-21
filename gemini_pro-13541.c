//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

// A structure to represent a word
typedef struct word {
  char *str;
  int count;
} word;

// A function to compare two words
int compare_words(const void *a, const void *b) {
  word *wa = (word *)a;
  word *wb = (word *)b;
  return strcmp(wa->str, wb->str);
}

// A function to read a file and count the words
int count_words(char *filename) {
  FILE *fp;
  char *line = NULL;
  size_t len = 0;
  ssize_t read;

  int word_count = 0;
  word words[MAX_WORDS];

  // Open the file
  fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("Error opening file");
    return 1;
  }

  // Read the file line by line
  while ((read = getline(&line, &len, fp)) != -1) {
    // Tokenize the line into words
    char *token = strtok(line, " ");
    while (token != NULL) {
      // Check if the word is already in the list
      int found = 0;
      for (int i = 0; i < word_count; i++) {
        if (strcmp(token, words[i].str) == 0) {
          words[i].count++;
          found = 1;
          break;
        }
      }

      // If the word is not in the list, add it
      if (!found) {
        words[word_count].str = strdup(token);
        words[word_count].count = 1;
        word_count++;
      }

      // Get the next token
      token = strtok(NULL, " ");
    }
  }

  // Close the file
  fclose(fp);

  // Sort the words
  qsort(words, word_count, sizeof(word), compare_words);

  // Print the words and their counts
  for (int i = 0; i < word_count; i++) {
    printf("%s: %d\n", words[i].str, words[i].count);
  }

  // Free the memory allocated for the words
  for (int i = 0; i < word_count; i++) {
    free(words[i].str);
  }

  return 0;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s filename\n", argv[0]);
    return 1;
  }

  // Count the words in the file
  count_words(argv[1]);

  return 0;
}