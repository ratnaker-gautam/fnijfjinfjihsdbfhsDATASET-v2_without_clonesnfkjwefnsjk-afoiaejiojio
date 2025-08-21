//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct Event {
    char name[50];
    int count;
    struct Event *left;
    struct Event *right;
} Event;

Event *create_event(const char *name) {
    Event *event = (Event *) malloc(sizeof(Event));
    strcpy(event->name, name);
    event->count = 1;
    event->left = NULL;
    event->right = NULL;
    return event;
}

void insert_event(Event **root, Event *event) {
    if (*root == NULL) {
        *root = event;
        return;
    }

    if (strcmp((*root)->name, event->name) < 0) {
        if ((*root)->right == NULL) {
            (*root)->right = event;
        } else {
            insert_event(&(*root)->right, event);
        }
    } else {
        if ((*root)->left == NULL) {
            (*root)->left = event;
        } else {
            insert_event(&(*root)->left, event);
        }
    }
}

void print_tree(Event *root, int level) {
    if (root == NULL) {
        return;
    }

    for (int i = 0; i < level; i++) {
        printf("  ");
    }

    printf("%s\n", root->name);

    if (root->left != NULL) {
        print_tree(root->left, level + 1);
    }

    if (root->right != NULL) {
        print_tree(root->right, level + 1);
    }
}

double entropy(Event *event) {
    if (event->count == 0) {
        return 0;
    }

    double prob = (double) event->count / (double) (event->count + event->left->count + event->right->count);

    return prob * log2(prob);
}

void calculate_entropy(Event *root) {
    if (root == NULL) {
        return;
    }

    double left_entropy = 0;
    double right_entropy = 0;

    if (root->left != NULL) {
        left_entropy = entropy(root->left);
    }

    if (root->right != NULL) {
        right_entropy = entropy(root->right);
    }

    double entropy_of_root = entropy(root);

    printf("%s: %f\n", root->name, entropy_of_root - (left_entropy / log2(2) + right_entropy / log2(2)));
}

int main() {
    Event *root = NULL;

    insert_event(&root, create_event("Event A"));
    insert_event(&root, create_event("Event B"));
    insert_event(&root, create_event("Event C"));
    insert_event(&root, create_event("Event D"));

    print_tree(root, 0);
    printf("\n");

    calculate_entropy(root);

    return 0;
}