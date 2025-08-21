//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
  char *data;
  struct Node *next;
} Node;

typedef struct Parser {
  char *buffer;
  int buffer_size;
  int position;
  Node *head;
} Parser;

Parser *parser_init(int size) {
  Parser *p = malloc(sizeof(Parser));
  p->buffer = malloc(size * MAX_BUFFER_SIZE);
  p->buffer_size = size * MAX_BUFFER_SIZE;
  p->position = 0;
  p->head = NULL;
  return p;
}

void parser_parse(Parser *p, char c) {
  if (p->head == NULL) {
    p->head = malloc(sizeof(Node));
    p->head->data = malloc(MAX_BUFFER_SIZE);
    p->head->next = NULL;
  }

  p->buffer[p->position++] = c;

  if (p->position >= p->buffer_size - 1) {
    p->position = 0;
  }

  if (c == '\n') {
    Node *new_node = malloc(sizeof(Node));
    new_node->data = malloc(MAX_BUFFER_SIZE);
    new_node->next = NULL;

    int i = 0;
    for (; i < p->position; i++) {
      new_node->data[i] = p->buffer[i];
    }

    new_node->data[p->position] = '\0';
    p->head->next = new_node;
    p->head = new_node;
  }
}

int main() {
  Parser *p = parser_init(10);
  parser_parse(p, 'a');
  parser_parse(p, 'b');
  parser_parse(p, '\n');
  parser_parse(p, 'c');
  parser_parse(p, '\n');
  parser_parse(p, 'd');

  Node *node = p->head;
  while (node) {
    printf("%s", node->data);
    printf("\n");
    node = node->next;
  }

  return 0;
}