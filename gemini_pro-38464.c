//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 30

typedef struct {
  char *word;
  int count;
} WordCount;

// Compares two WordCount structs by word
int compareWords(const void *a, const void *b) {
  WordCount *wc1 = (WordCount *)a;
  WordCount *wc2 = (WordCount *)b;
  return strcmp(wc1->word, wc2->word);
}

// Reads a file into a list of WordCount structs
void readFile(char *filename, WordCount *words) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening file");
    exit(1);
  }

  char line[1024];
  while (fgets(line, sizeof(line), file)) {
    char *word = strtok(line, " ,.-?!");
    while (word != NULL) {
      int i;
      for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word == NULL) {
          words[i].word = strdup(word);
          words[i].count = 1;
          break;
        } else if (strcmp(words[i].word, word) == 0) {
          words[i].count++;
          break;
        }
      }
      if (i == MAX_WORDS) {
        fprintf(stderr, "Error: Too many unique words\n");
        exit(1);
      }
      word = strtok(NULL, " ,.-?!");
    }
  }

  fclose(file);
}

// Prints the list of WordCount structs
void printWords(WordCount *words) {
  int i;
  for (i = 0; i < MAX_WORDS; i++) {
    if (words[i].word != NULL) {
      printf("%s: %d\n", words[i].word, words[i].count);
    }
  }
}

// Frees the memory allocated for the list of WordCount structs
void freeWords(WordCount *words) {
  int i;
  for (i = 0; i < MAX_WORDS; i++) {
    if (words[i].word != NULL) {
      free(words[i].word);
    }
  }
}

// Main function
int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(1);
  }

  // Create a list of WordCount structs to store the words and their counts
  WordCount words[MAX_WORDS];
  int i;
  for (i = 0; i < MAX_WORDS; i++) {
    words[i].word = NULL;
    words[i].count = 0;
  }

  // Read the file into the list of WordCount structs
  readFile(argv[1], words);

  // Sort the list of WordCount structs by word
  qsort(words, MAX_WORDS, sizeof(WordCount), compareWords);

  // Print the list of WordCount structs
  printWords(words);

  // Free the memory allocated for the list of WordCount structs
  freeWords(words);

  return 0;
}