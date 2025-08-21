//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLINE 1024

typedef struct Node {
  char *word;
  int count;
  struct Node *next;
} Node;

Node *head = NULL;

void add_word(char *word) {
  Node *curr = head;
  while (curr != NULL) {
    if (strcmp(curr->word, word) == 0) {
      curr->count++;
      return;
    }
    curr = curr->next;
  }

  Node *new_node = malloc(sizeof(Node));
  new_node->word = strdup(word);
  new_node->count = 1;
  new_node->next = head;
  head = new_node;
}

void print_words(void) {
  Node *curr = head;
  while (curr != NULL) {
    printf("%s: %d\n", curr->word, curr->count);
    curr = curr->next;
  }
}

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "r");
  if (fp == NULL) {
    perror(argv[1]);
    return 1;
  }

  char line[MAXLINE];
  while (fgets(line, MAXLINE, fp) != NULL) {
    char *word = strtok(line, " \t\n");
    while (word != NULL) {
      add_word(word);
      word = strtok(NULL, " \t\n");
    }
  }

  fclose(fp);

  print_words();

  return 0;
}