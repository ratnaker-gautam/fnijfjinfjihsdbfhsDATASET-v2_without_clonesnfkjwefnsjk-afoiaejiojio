//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  int key;
  char *value;
  struct node *left;
  struct node *right;
} node_t;

typedef struct database {
  node_t *root;
} database_t;

// Create a new database.
database_t *database_create(void) {
  database_t *db = malloc(sizeof(database_t));
  db->root = NULL;
  return db;
}

// Destroy a database.
void database_destroy(database_t *db) {
  if (db->root != NULL) {
    database_destroy_helper(db->root);
  }
  free(db);
}

// Destroy a node.
void database_destroy_helper(node_t *node) {
  if (node->left != NULL) {
    database_destroy_helper(node->left);
  }
  if (node->right != NULL) {
    database_destroy_helper(node->right);
  }
  free(node->value);
  free(node);
}

// Insert a key-value pair into a database.
void database_insert(database_t *db, int key, char *value) {
  node_t *new_node = malloc(sizeof(node_t));
  new_node->key = key;
  new_node->value = strdup(value);
  new_node->left = NULL;
  new_node->right = NULL;

  if (db->root == NULL) {
    db->root = new_node;
  } else {
    node_t *current_node = db->root;
    while (1) {
      if (key < current_node->key) {
        if (current_node->left == NULL) {
          current_node->left = new_node;
          break;
        } else {
          current_node = current_node->left;
        }
      } else {
        if (current_node->right == NULL) {
          current_node->right = new_node;
          break;
        } else {
          current_node = current_node->right;
        }
      }
    }
  }
}

// Search for a key in a database.
char *database_search(database_t *db, int key) {
  node_t *current_node = db->root;

  while (current_node != NULL) {
    if (key == current_node->key) {
      return current_node->value;
    } else if (key < current_node->key) {
      current_node = current_node->left;
    } else {
      current_node = current_node->right;
    }
  }

  return NULL;
}

// Print a database.
void database_print(database_t *db) {
  if (db->root == NULL) {
    printf("Database is empty.\n");
    return;
  }

  node_t *current_node = db->root;
  while (current_node != NULL) {
    printf("%d: %s\n", current_node->key, current_node->value);
    current_node = current_node->left;
  }
}

// Main function.
int main(void) {
  // Create a database.
  database_t *db = database_create();

  // Insert some key-value pairs into the database.
  database_insert(db, 1, "One");
  database_insert(db, 2, "Two");
  database_insert(db, 3, "Three");
  database_insert(db, 4, "Four");
  database_insert(db, 5, "Five");

  // Search for a key in the database.
  char *value = database_search(db, 3);
  if (value != NULL) {
    printf("Found value: %s\n", value);
  } else {
    printf("Key not found.\n");
  }

  // Print the database.
  database_print(db);

  // Destroy the database.
  database_destroy(db);

  return 0;
}