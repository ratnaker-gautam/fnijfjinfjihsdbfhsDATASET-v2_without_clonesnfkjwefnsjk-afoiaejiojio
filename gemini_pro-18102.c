//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_LEN 50

char *words[MAX_WORDS];
int num_words = 0;

void load_dictionary() {
  FILE *fp = fopen("dictionary.txt", "r");
  if (fp == NULL) {
    perror("Error opening dictionary file");
    exit(1);
  }

  char line[MAX_LEN];
  while (fgets(line, MAX_LEN, fp)) {
    words[num_words++] = strdup(line);
  }

  fclose(fp);
}

int check_spelling(char *word) {
  for (int i = 0; i < num_words; i++) {
    if (strcmp(word, words[i]) == 0) {
      return 1;
    }
  }

  return 0;
}

int main() {
  load_dictionary();

  char input[MAX_LEN];
  printf("Enter a word to check: ");
  scanf("%s", input);

  int result = check_spelling(input);

  if (result == 1) {
    printf("%s is spelled correctly.\n", input);
  } else {
    printf("%s is spelled incorrectly.\n", input);
  }

  return 0;
}