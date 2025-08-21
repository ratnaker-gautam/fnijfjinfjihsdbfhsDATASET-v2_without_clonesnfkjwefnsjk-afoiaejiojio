//GEMINI-pro DATASET v1.0 Category: Database Indexing System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char *key;
    int value;
    struct Node *left;
    struct Node *right;
};

struct Database {
    struct Node *root;
};

struct Database *create_database() {
    struct Database *db = malloc(sizeof(struct Database));
    db->root = NULL;
    return db;
}

struct Node *create_node(char *key, int value) {
    struct Node *node = malloc(sizeof(struct Node));
    node->key = key;
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void insert_node(struct Database *db, char *key, int value) {
    struct Node *node = create_node(key, value);

    if (db->root == NULL) {
        db->root = node;
        return;
    }

    struct Node *current = db->root;
    while (current != NULL) {
        if (strcmp(key, current->key) < 0) {
            if (current->left == NULL) {
                current->left = node;
                return;
            } else {
                current = current->left;
            }
        } else {
            if (current->right == NULL) {
                current->right = node;
                return;
            } else {
                current = current->right;
            }
        }
    }
}

int get_value(struct Database *db, char *key) {
    struct Node *current = db->root;

    while (current != NULL) {
        if (strcmp(key, current->key) == 0) {
            return current->value;
        } else if (strcmp(key, current->key) < 0) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return -1;
}

void print_database(struct Database *db) {
    struct Node *current = db->root;

    while (current != NULL) {
        printf("%s: %d\n", current->key, current->value);
        current = current->left;
    }
}

void free_database(struct Database *db) {
    struct Node *current = db->root;

    while (current != NULL) {
        struct Node *next = current->left;
        free(current);
        current = next;
    }

    free(db);
}

int main() {
    struct Database *db = create_database();

    insert_node(db, "name", "John Doe");
    insert_node(db, "age", "30");
    insert_node(db, "city", "New York");

    printf("Name: %s\n", get_value(db, "name"));
    printf("Age: %s\n", get_value(db, "age"));
    printf("City: %s\n", get_value(db, "city"));
    
    free_database(db);

    return 0;
}