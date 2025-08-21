//GEMINI-pro DATASET v1.0 Category: Building a XML Parser ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  char *name;
  struct node *parent;
  struct node **children;
  int num_children;
  int max_children;
} node;

node *create_node(char *name) {
  node *new_node = malloc(sizeof(node));
  new_node->name = malloc(strlen(name) + 1);
  strcpy(new_node->name, name);
  new_node->parent = NULL;
  new_node->children = NULL;
  new_node->num_children = 0;
  new_node->max_children = 0;
  return new_node;
}

void add_child(node *parent, node *child) {
  if (parent->num_children == parent->max_children) {
    parent->max_children *= 2;
    parent->children = realloc(parent->children, sizeof(node *) * parent->max_children);
  }
  parent->children[parent->num_children++] = child;
  child->parent = parent;
}

void print_tree(node *root, int depth) {
  for (int i = 0; i < depth; i++) {
    printf(" ");
  }
  printf("%s\n", root->name);
  for (int i = 0; i < root->num_children; i++) {
    print_tree(root->children[i], depth + 1);
  }
}

void free_tree(node *root) {
  for (int i = 0; i < root->num_children; i++) {
    free_tree(root->children[i]);
  }
  free(root->name);
  free(root->children);
  free(root);
}

int main() {
  char *xml = "<root><child1><grandchild1></grandchild1><grandchild2></grandchild2></child1><child2></child2></root>";

  node *root = create_node("root");

  char *token = strtok(xml, "<>");
  while (token != NULL) {
    if (token[0] == '/') {
      node *current_node = root;
      while (strcmp(current_node->name, token + 1) != 0) {
        current_node = current_node->parent;
      }
      current_node = current_node->parent;
    } else {
      node *new_node = create_node(token);
      add_child(root, new_node);
    }
    token = strtok(NULL, "<>");
  }

  print_tree(root, 0);

  free_tree(root);

  return 0;
}