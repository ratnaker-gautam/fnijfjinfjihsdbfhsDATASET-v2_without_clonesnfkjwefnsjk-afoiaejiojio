//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SPAM_WORDS 1000
#define MAX_SPAM_SCORE 100

typedef struct {
  char *word;
  int score;
} spam_word_t;

spam_word_t spam_words[MAX_SPAM_WORDS];
int num_spam_words = 0;

int load_spam_words(const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return -1;
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    char *word = strtok(line, " ");
    if (word == NULL) {
      continue;
    }

    char *score_str = strtok(NULL, " ");
    if (score_str == NULL) {
      continue;
    }

    int score = atoi(score_str);
    if (score < 0 || score > MAX_SPAM_SCORE) {
      continue;
    }

    spam_words[num_spam_words].word = strdup(word);
    spam_words[num_spam_words].score = score;
    num_spam_words++;
  }

  fclose(fp);

  return 0;
}

int check_spam(const char *text) {
  int spam_score = 0;

  char *word = strtok(text, " ");
  while (word != NULL) {
    for (int i = 0; i < num_spam_words; i++) {
      if (strcmp(word, spam_words[i].word) == 0) {
        spam_score += spam_words[i].score;
      }
    }

    word = strtok(NULL, " ");
  }

  return spam_score;
}

int main(int argc, char **argv) {
  if (argc != 3) {
    fprintf(stderr, "Usage: %s <spam word list> <text file>\n", argv[0]);
    return -1;
  }

  if (load_spam_words(argv[1]) != 0) {
    fprintf(stderr, "Error: could not load spam word list\n");
    return -1;
  }

  FILE *fp = fopen(argv[2], "r");
  if (fp == NULL) {
    fprintf(stderr, "Error: could not open text file\n");
    return -1;
  }

  fseek(fp, 0, SEEK_END);
  long text_size = ftell(fp);
  rewind(fp);

  char *text = malloc(text_size + 1);
  if (text == NULL) {
    fprintf(stderr, "Error: could not allocate memory for text\n");
    return -1;
  }

  fread(text, 1, text_size, fp);
  text[text_size] = '\0';

  int spam_score = check_spam(text);

  printf("Spam score: %d\n", spam_score);

  free(text);
  fclose(fp);

  return 0;
}