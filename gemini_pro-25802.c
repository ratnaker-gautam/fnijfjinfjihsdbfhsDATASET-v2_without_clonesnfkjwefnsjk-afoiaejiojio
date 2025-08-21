//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct spam_filter {
  char *word;
  int count;
};

struct spam_filter *filters;
int num_filters;

int init_filters(void) {
  num_filters = 0;
  filters = malloc(sizeof(struct spam_filter) * 100);
  if (filters == NULL) {
    return -1;
  }

  // Add some common spam words to the filter list
  add_filter("free");
  add_filter("money");
  add_filter("click");
  add_filter("win");
  add_filter("offer");

  return 0;
}

void add_filter(char *word) {
  filters[num_filters].word = strdup(word);
  filters[num_filters].count = 0;
  num_filters++;
}

int check_spam(char *text) {
  int i;
  int spam_score = 0;

  for (i = 0; i < num_filters; i++) {
    if (strstr(text, filters[i].word) != NULL) {
      filters[i].count++;
      spam_score++;
    }
  }

  return spam_score;
}

int main(int argc, char *argv[]) {
  int i;
  int spam_score;
  char *text;

  if (argc != 2) {
    printf("Usage: %s <text>\n", argv[0]);
    return 1;
  }

  text = argv[1];

  if (init_filters() != 0) {
    printf("Error initializing spam filters\n");
    return 1;
  }

  spam_score = check_spam(text);

  printf("Spam score: %d\n", spam_score);

  for (i = 0; i < num_filters; i++) {
    printf("%s: %d\n", filters[i].word, filters[i].count);
  }

  return 0;
}