//Gemma-7B DATASET v1.0 Category: Metadata Extractor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 1024

typedef struct Token {
  char *name;
  int value;
  struct Token *next;
} Token;

Token *tokenize(char *source) {
  char *p = source;
  Token *head = NULL;
  Token *tail = NULL;

  while (p) {
    char token[MAX_TOKENS];
    int i = 0;

    for (; *p && !isspace(*p) && i < MAX_TOKENS; p++, i++) {
      token[i] = *p;
    }
    token[i] = '\0';

    if (!head) {
      head = tail = malloc(sizeof(Token));
      head->name = strdup(token);
      head->value = atoi(token);
    } else {
      tail->next = malloc(sizeof(Token));
      tail = tail->next;
      tail->name = strdup(token);
      tail->value = atoi(token);
    }
  }

  return head;
}

int main() {
  char source[] = "This is a string with tokens, like numbers, words and punctuation.";

  Token *tokens = tokenize(source);

  for (Token *t = tokens; t; t = t->next) {
    printf("%s: %d\n", t->name, t->value);
  }

  return 0;
}