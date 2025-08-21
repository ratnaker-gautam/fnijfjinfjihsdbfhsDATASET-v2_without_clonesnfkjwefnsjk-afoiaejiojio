//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  char *name;
  char *value;
  struct node *children;
  struct node *next;
} node;

node *parse_xml(char *xml) {
  node *root = NULL;
  node *current = NULL;
  char *tag = NULL;
  char *value = NULL;
  int in_tag = 0;
  int in_value = 0;
  int len = strlen(xml);
  for (int i = 0; i < len; i++) {
    char c = xml[i];
    if (c == '<') {
      in_tag = 1;
      if (current != NULL) {
        current->next = malloc(sizeof(node));
        current = current->next;
      } else {
        root = malloc(sizeof(node));
        current = root;
      }
    } else if (c == '>') {
      in_tag = 0;
      if (tag != NULL) {
        current->name = malloc(strlen(tag) + 1);
        strcpy(current->name, tag);
        free(tag);
        tag = NULL;
      }
      if (value != NULL) {
        current->value = malloc(strlen(value) + 1);
        strcpy(current->value, value);
        free(value);
        value = NULL;
      }
    } else if (in_tag) {
      if (tag == NULL) {
        tag = malloc(1);
        tag[0] = '\0';
      }
      char *new_tag = malloc(strlen(tag) + 2);
      strcpy(new_tag, tag);
      new_tag[strlen(tag)] = c;
      new_tag[strlen(tag) + 1] = '\0';
      free(tag);
      tag = new_tag;
    } else if (c == '"') {
      in_value = !in_value;
    } else if (in_value) {
      if (value == NULL) {
        value = malloc(1);
        value[0] = '\0';
      }
      char *new_value = malloc(strlen(value) + 2);
      strcpy(new_value, value);
      new_value[strlen(value)] = c;
      new_value[strlen(value) + 1] = '\0';
      free(value);
      value = new_value;
    }
  }
  return root;
}

void print_xml(node *node) {
  if (node == NULL) {
    return;
  }
  printf("<%s>", node->name);
  if (node->value != NULL) {
    printf("%s", node->value);
  }
  if (node->children != NULL) {
    print_xml(node->children);
  }
  printf("</%s>", node->name);
}

int main() {
  char *xml = "<root><child1>value1</child1><child2><child3>value2</child3><child4>value3</child4></child2></root>";
  node *root = parse_xml(xml);
  print_xml(root);
  return 0;
}