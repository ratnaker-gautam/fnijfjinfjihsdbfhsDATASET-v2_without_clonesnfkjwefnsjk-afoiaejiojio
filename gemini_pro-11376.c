//GEMINI-pro DATASET v1.0 Category: Binary search trees ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct bstree bstree;
struct bstree {
  bstree *left;
  bstree *right;
  char *key;
  int val;
};

bstree *new_bstree() {
  bstree *t = malloc(sizeof *t);
  t->left = NULL;
  t->right = NULL;
  t->key = malloc(16);
  t->val = 0;
  return t;
}

void free_bstree(bstree *t) {
  if (t == NULL) return;
  free_bstree(t->left);
  free_bstree(t->right);
  free(t);
}

void insert(bstree *t, char *key, int val) {
  if (strcmp(key, t->key) == 0) {
    t->val = val;
    return;
  }
  if (strcmp(key, t->key) < 0) {
    if (t->left == NULL) {
      t->left = new_bstree();
      strcpy(t->left->key, key);
      t->left->val = val;
    } else {
      insert(t->left, key, val);
    }
  } else {
    if (t->right == NULL) {
      t->right = new_bstree();
      strcpy(t->right->key, key);
      t->right->val = val;
    } else {
      insert(t->right, key, val);
    }
  }
}

int lookup(bstree *t, char *key) {
  if (strcmp(key, t->key) == 0) {
    return t->val;
  }
  if (strcmp(key, t->key) < 0) {
    if (t->left == NULL) {
      return 0;
    } else {
      return lookup(t->left, key);
    }
  } else {
    if (t->right == NULL) {
      return 0;
    } else {
      return lookup(t->right, key);
    }
  }
}

void print_bstree(bstree *t) {
  if (t == NULL) {
    return;
  }
  print_bstree(t->left);
  printf("%s: %d\n", t->key, t->val);
  print_bstree(t->right);
}

int main() {
  bstree *t = new_bstree();

  insert(t, "hello", 1);
  insert(t, "world", 2);
  insert(t, "foo", 3);

  printf("hello: %d\n", lookup(t, "hello"));
  printf("world: %d\n", lookup(t, "world"));
  printf("foo: %d\n", lookup(t, "foo"));

  print_bstree(t);

  free_bstree(t);

  return 0;
}