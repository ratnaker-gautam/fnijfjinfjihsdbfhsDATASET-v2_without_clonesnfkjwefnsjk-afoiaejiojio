//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SPAM_WORDS 100
#define MAX_SPAM_SCORE 100

typedef struct {
  char *word;
  int score;
} SpamWord;

SpamWord spam_words[MAX_SPAM_WORDS];
int num_spam_words;

int load_spam_words(const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return -1;
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    char *word = strtok(line, " \n");
    if (word == NULL) {
      continue;
    }

    int score = atoi(strtok(NULL, " \n"));
    if (score == 0) {
      continue;
    }

    spam_words[num_spam_words].word = strdup(word);
    spam_words[num_spam_words].score = score;
    num_spam_words++;
  }

  fclose(fp);

  return 0;
}

int is_spam(const char *message) {
  int score = 0;

  char *word = strtok(message, " \n");
  while (word != NULL) {
    for (int i = 0; i < num_spam_words; i++) {
      if (strcmp(word, spam_words[i].word) == 0) {
        score += spam_words[i].score;
        break;
      }
    }

    word = strtok(NULL, " \n");
  }

  return score >= MAX_SPAM_SCORE;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  if (load_spam_words(argv[1]) != 0) {
    fprintf(stderr, "Error loading spam words from file '%s'\n", argv[1]);
    return EXIT_FAILURE;
  }

  char message[1024];
  while (fgets(message, sizeof(message), stdin) != NULL) {
    if (is_spam(message)) {
      printf("SPAM\n");
    } else {
      printf("NOT SPAM\n");
    }
  }

  return EXIT_SUCCESS;
}