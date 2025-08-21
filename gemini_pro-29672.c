//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  char *word;
  int count;
  struct node *next;
} node;

node *head = NULL;

void insert(char *word) {
  node *new_node = (node *)malloc(sizeof(node));
  new_node->word = strdup(word);
  new_node->count = 1;
  new_node->next = head;
  head = new_node;
}

int find(char *word) {
  node *current = head;
  while (current != NULL) {
    if (strcmp(current->word, word) == 0) {
      return current->count;
    }
    current = current->next;
  }
  return 0;
}

void print() {
  node *current = head;
  while (current != NULL) {
    printf("%s: %d\n", current->word, current->count);
    current = current->next;
  }
}

int main() {
  char *text = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Maecenas eget lacus eget nunc tincidunt laoreet. Sed eget lacus eget nunc tincidunt laoreet. Maecenas eget lacus eget nunc tincidunt laoreet. Sed eget lacus eget nunc tincidunt laoreet.";

  char *token = strtok(text, " ,.");
  while (token != NULL) {
    int count = find(token);
    if (count == 0) {
      insert(token);
    } else {
      node *current = head;
      while (current != NULL) {
        if (strcmp(current->word, token) == 0) {
          current->count++;
          break;
        }
        current = current->next;
      }
    }
    token = strtok(NULL, " ,.");
  }

  print();

  return 0;
}