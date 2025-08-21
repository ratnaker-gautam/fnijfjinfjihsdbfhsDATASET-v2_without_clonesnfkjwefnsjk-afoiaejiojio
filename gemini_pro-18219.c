//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 20
#define MAX_WORDS 1000

char *alien_words[MAX_WORDS];
int alien_words_count = 0;

void load_alien_words() {
  FILE *fp = fopen("alien_words.txt", "r");
  if (fp == NULL) {
    perror("Error opening alien_words.txt");
    exit(1);
  }

  char line[MAX_WORD_LEN + 1];
  while (fgets(line, sizeof(line), fp) != NULL) {
    line[strcspn(line, "\n")] = '\0';  // Remove trailing newline
    alien_words[alien_words_count++] = strdup(line);
  }

  fclose(fp);
}

int translate_word(char *word) {
  for (int i = 0; i < alien_words_count; i++) {
    if (strcmp(word, alien_words[i]) == 0) {
      return i + 1;
    }
  }

  return -1;
}

void translate_text(char *text) {
  char *word;
  char *rest = text;

  while ((word = strtok_r(rest, " ", &rest))) {
    int translation = translate_word(word);
    if (translation != -1) {
      printf("%d ", translation);
    } else {
      printf("%s ", word);
    }
  }

  printf("\n");
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <text>\n", argv[0]);
    exit(1);
  }

  load_alien_words();
  translate_text(argv[1]);

  return 0;
}