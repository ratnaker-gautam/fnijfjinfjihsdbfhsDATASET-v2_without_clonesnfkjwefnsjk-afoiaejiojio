//MISTRAL-7B DATASET v1.0 Category: Binary search trees ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 50

typedef struct node {
    char name[MAX_NAME_LEN + 1];
    int age;
    struct node *left, *right;
} Node;

void str_copy(char *dest, const char *src) {
    strcpy(dest, src);
    dest[strlen(src)] = '\0';
}

Node *create_node(const char *name, int age) {
    Node *new_node = (Node *)calloc(1, sizeof(Node));
    if (new_node) {
        str_copy(new_node->name, name);
        new_node->age = age;
        new_node->left = NULL;
        new_node->right = NULL;
    }
    return new_node;
}

void insert(Node **root, const char *name, int age) {
    if (*root == NULL) {
        *root = create_node(name, age);
        return;
    }

    Node *current = *root;
    while (1) {
        if (strcmp(name, current->name) < 0) {
            if (current->left == NULL) {
                current->left = create_node(name, age);
                break;
            }
            current = current->left;
        } else if (strcmp(name, current->name) > 0) {
            if (current->right == NULL) {
                current->right = create_node(name, age);
                break;
            }
            current = current->right;
        } else {
            fprintf(stderr, "Name %s already exists in the tree!\n", name);
            free(create_node(name, age));
            return;
        }
    }
}

void print_tree(Node *root, int level) {
    if (root == NULL)
        return;

    for (int i = 0; i < level; ++i)
        printf("  ");

    printf("%s (%d)\n", root->name, root->age);

    print_tree(root->left, level + 1);
    print_tree(root->right, level + 1);
}

int main() {
    Node *root = NULL;

    const char *names[] = {"Alice", "Bob", "Charlie", "David", "Eve"};
    int ages[] = {25, 30, 35, 40, 45};

    for (size_t i = 0; i < sizeof(names) / sizeof(char *); ++i)
        insert(&root, names[i], ages[i]);

    print_tree(root, 0);

    return 0;
}