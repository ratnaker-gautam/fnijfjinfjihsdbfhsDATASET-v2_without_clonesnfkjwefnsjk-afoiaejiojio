//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_DICT_SIZE 10000

typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} Word;

Word dictionary[MAX_DICT_SIZE];
int dict_size = 0;

int compare_words(const void *a, const void *b) {
  Word *w1 = (Word *)a;
  Word *w2 = (Word *)b;
  return strcmp(w1->word, w2->word);
}

void load_dictionary(const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    fprintf(stderr, "Error opening dictionary file.\n");
    exit(EXIT_FAILURE);
  }

  char line[MAX_WORD_LENGTH];
  while (fgets(line, MAX_WORD_LENGTH, fp) != NULL) {
    line[strcspn(line, "\r\n")] = '\0';  // Remove trailing newline
    strcpy(dictionary[dict_size].word, line);
    dictionary[dict_size].count = 0;
    dict_size++;
  }

  fclose(fp);

  qsort(dictionary, dict_size, sizeof(Word), compare_words);
}

int check_spelling(const char *word) {
  int left = 0;
  int right = dict_size - 1;

  while (left <= right) {
    int mid = (left + right) / 2;
    int compare = strcmp(word, dictionary[mid].word);

    if (compare == 0) {
      return 1;  // Word found in dictionary
    } else if (compare < 0) {
      right = mid - 1;
    } else {
      left = mid + 1;
    }
  }

  return 0;  // Word not found in dictionary
}

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <dictionary file> <text file>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  load_dictionary(argv[1]);

  FILE *fp = fopen(argv[2], "r");
  if (fp == NULL) {
    fprintf(stderr, "Error opening text file.\n");
    exit(EXIT_FAILURE);
  }

  char word[MAX_WORD_LENGTH];
  while (fscanf(fp, "%s", word) != EOF) {
    for (int i = 0; word[i] != '\0'; i++) {
      word[i] = tolower(word[i]);
    }

    if (!check_spelling(word)) {
      printf("%s\n", word);
    }
  }

  fclose(fp);

  return EXIT_SUCCESS;
}