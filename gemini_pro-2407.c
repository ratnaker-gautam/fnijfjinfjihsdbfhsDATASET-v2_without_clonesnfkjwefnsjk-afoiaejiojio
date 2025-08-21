//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
  char word[MAX_WORD_LENGTH];
  int count;
} Word;

Word dictionary[MAX_WORDS];
int num_words = 0;

int compare_words(const void *a, const void *b) {
  return strcmp(((Word *)a)->word, ((Word *)b)->word);
}

void load_dictionary() {
  FILE *fp = fopen("dictionary.txt", "r");
  if (fp == NULL) {
    perror("Error opening dictionary file");
    exit(1);
  }

  char line[MAX_WORD_LENGTH];
  while (fgets(line, MAX_WORD_LENGTH, fp) != NULL) {
    char *word = strtok(line, "\n");
    if (word != NULL) {
      strcpy(dictionary[num_words].word, word);
      dictionary[num_words].count = 0;
      num_words++;
    }
  }

  fclose(fp);
}

int check_spelling(char *word) {
  int low = 0;
  int high = num_words - 1;
  int mid;

  while (low <= high) {
    mid = (low + high) / 2;
    int cmp = strcmp(word, dictionary[mid].word);
    if (cmp == 0) {
      return 1;
    } else if (cmp < 0) {
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  return 0;
}

void spell_check(char *text) {
  char *word = strtok(text, " ");
  while (word != NULL) {
    for (int i = 0; i < strlen(word); i++) {
      word[i] = tolower(word[i]);
    }

    if (!check_spelling(word)) {
      printf("The word \"%s\" is not spelled correctly.\n", word);
    }

    word = strtok(NULL, " ");
  }
}

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <text file>\n", argv[0]);
    exit(1);
  }

  load_dictionary();

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror("Error opening text file");
    exit(1);
  }

  char text[10000];
  fread(text, sizeof(char), 10000, fp);
  fclose(fp);

  spell_check(text);

  return 0;
}