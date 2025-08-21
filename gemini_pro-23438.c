//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
  char *word;
  int count;
} WordCount;

int compareWordCount(const void *, const void *);

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s filename\n", argv[0]);
    return 1;
  }

  FILE *file = fopen(argv[1], "r");
  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  char *line = NULL;
  size_t len = 0;
  ssize_t read;

  WordCount wordCounts[MAX_WORDS];
  int numWords = 0;

  while ((read = getline(&line, &len, file)) != -1) {
    char *word = strtok(line, " ");
    while (word != NULL) {
      int found = 0;
      for (int i = 0; i < numWords; i++) {
        if (strcmp(word, wordCounts[i].word) == 0) {
          wordCounts[i].count++;
          found = 1;
          break;
        }
      }
      if (!found) {
        wordCounts[numWords].word = strdup(word);
        wordCounts[numWords].count = 1;
        numWords++;
      }
      word = strtok(NULL, " ");
    }
  }

  qsort(wordCounts, numWords, sizeof(WordCount), compareWordCount);

  printf("Word Count Results:\n");
  for (int i = 0; i < numWords; i++) {
    printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
  }

  for (int i = 0; i < numWords; i++) {
    free(wordCounts[i].word);
  }
  free(line);
  fclose(file);

  return 0;
}

int compareWordCount(const void *a, const void *b) {
  const WordCount *wa = (const WordCount *)a;
  const WordCount *wb = (const WordCount *)b;
  return wb->count - wa->count;
}