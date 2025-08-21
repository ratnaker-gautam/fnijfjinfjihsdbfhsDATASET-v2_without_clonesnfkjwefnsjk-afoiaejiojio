//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

struct word_t {
  char word[MAX_WORD_LENGTH];
  int count;
};

int compare(const void *a, const void *b) {
  return strcmp(*(char **)a, *(char **)b);
}

int main(int argc, char *argv[]) {
  FILE *file;
  char line[1000];
  int line_count = 0;
  int word_count = 0;
  struct word_t words[MAX_WORDS];

  if (argc < 2) {
    printf("Usage: %s filename\n", argv[0]);
    exit(1);
  }

  file = fopen(argv[1], "r");
  if (file == NULL) {
    printf("Error: could not open file '%s'\n", argv[1]);
    exit(1);
  }

  while (fgets(line, sizeof(line), file)!= NULL) {
    line_count++;

    char *word = strtok(line, " \t\n\r\f\v.,?!;:\"'()[]{}<>");
    while (word!= NULL) {
      int i;
      for (i = 0; i < MAX_WORDS && words[i].count > 0; i++) {
        if (strcmp(word, words[i].word) == 0) {
          words[i].count++;
          break;
        }
      }
      if (i == MAX_WORDS) {
        printf("Error: too many unique words\n");
        exit(1);
      } else if (i == 0) {
        strcpy(words[i].word, word);
        words[i].count = 1;
      }
      word = strtok(NULL, " \t\n\r\f\v.,?!;:\"'()[]{}<>");
    }
  }

  qsort(words, word_count, sizeof(struct word_t), compare);

  printf("Total words: %d\n", word_count);
  printf("Unique words: %d\n", word_count);
  printf("Line count: %d\n", line_count);

  for (int i = 0; i < word_count; i++) {
    printf("%s: %d\n", words[i].word, words[i].count);
  }

  fclose(file);
  return 0;
}