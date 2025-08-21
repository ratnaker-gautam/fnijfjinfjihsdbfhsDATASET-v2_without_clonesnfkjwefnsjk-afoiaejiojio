//Gemma-7B DATASET v1.0 Category: Word Count Tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_WORDS 1000

char *word_list[MAX_WORDS];

void read_words(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (!fp) {
    exit(1);
  }

  int i = 0;
  char line[1024];
  while (fgets(line, 1024, fp) != NULL) {
    char *word = strtok(line, " ");
    while (word) {
      word_list[i++] = strdup(word);
      word = strtok(NULL, " ");
    }
  }

  fclose(fp);
}

void check_word(char *word) {
  for (int i = 0; i < MAX_WORDS; i++) {
    if (strcmp(word, word_list[i]) == 0) {
      printf("Word found!\n");
      exit(1);
    }
  }

  printf("Word not found.\n");
  exit(1);
}

int main() {
  read_words("words.txt");

  char word_to_check[256];
  printf("Enter word: ");
  scanf("%s", word_to_check);

  check_word(word_to_check);

  return 0;
}