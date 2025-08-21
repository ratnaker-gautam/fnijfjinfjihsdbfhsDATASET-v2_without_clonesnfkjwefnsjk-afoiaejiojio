//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define NUM_MAX_WORDS 1000

char dictionary[NUM_MAX_WORDS][MAX_WORD_LEN];
int num_words;

void add_word(char *word) {
  if (num_words >= NUM_MAX_WORDS) {
    printf("Dictionary is full.\n");
    return;
  }
  strcpy(dictionary[num_words], word);
  num_words++;
}

int is_valid_word(char *word) {
  for (int i = 0; i < num_words; i++) {
    if (strcasecmp(dictionary[i], word) == 0) {
      return 1;
    }
  }
  return 0;
}

int main() {
  char line[100];
  char *token;
  num_words = 0;

  add_word("the");
  add_word("a");
  add_word("an");
  add_word("is");
  add_word("are");
  add_word("in");
  add_word("on");

  printf("Enter a line of text: ");
  fgets(line, sizeof(line), stdin);

  token = strtok(line, " ");
  while (token != NULL) {
    if (!is_valid_word(token)) {
      printf("'%s' is not a valid word.\n", token);
    }
    token = strtok(NULL, " ");
  }

  return 0;
}