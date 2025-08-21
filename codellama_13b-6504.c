//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 256
#define MAX_LINE_LENGTH 1024

typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} WordCount;

void count_words(FILE* fp, WordCount* word_counts, int num_words) {
  char line[MAX_LINE_LENGTH];
  char* word;
  int line_number = 1;
  while (fgets(line, MAX_LINE_LENGTH, fp)) {
    word = strtok(line, " ");
    while (word != NULL) {
      for (int i = 0; i < num_words; i++) {
        if (strcmp(word, word_counts[i].word) == 0) {
          word_counts[i].count++;
          break;
        }
      }
      word = strtok(NULL, " ");
    }
    line_number++;
  }
}

int main(int argc, char* argv[]) {
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  FILE* fp = fopen(argv[1], "r");
  if (fp == NULL) {
    printf("Error: Could not open file %s\n", argv[1]);
    return 1;
  }

  int num_words = 0;
  WordCount* word_counts = NULL;
  count_words(fp, word_counts, num_words);

  for (int i = 0; i < num_words; i++) {
    printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
  }

  free(word_counts);
  fclose(fp);
  return 0;
}