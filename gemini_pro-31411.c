//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  char *word;
  int count;
  struct node *next;
} node_t;

node_t *head = NULL;

void add_word(char *word) {
  node_t *new_node = malloc(sizeof(node_t));
  new_node->word = strdup(word);
  new_node->count = 1;
  new_node->next = head;
  head = new_node;
}

void increment_count(char *word) {
  node_t *current = head;
  while (current != NULL) {
    if (strcmp(current->word, word) == 0) {
      current->count++;
      return;
    }
    current = current->next;
  }
  add_word(word);
}

void print_word_counts() {
  node_t *current = head;
  while (current != NULL) {
    printf("%s: %d\n", current->word, current->count);
    current = current->next;
  }
}

int main() {
  char *filename = "romeoandjuliet.txt";
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening file");
    return EXIT_FAILURE;
  }

  char buffer[256];
  while (fgets(buffer, sizeof(buffer), file)) {
    char *word = strtok(buffer, " ");
    while (word != NULL) {
      increment_count(word);
      word = strtok(NULL, " ");
    }
  }

  fclose(file);
  print_word_counts();
  return EXIT_SUCCESS;
}