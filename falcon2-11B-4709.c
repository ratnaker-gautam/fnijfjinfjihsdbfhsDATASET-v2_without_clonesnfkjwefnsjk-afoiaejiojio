//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024

typedef struct tag_node {
    char tag[20];
    int level;
    struct tag_node *next;
} node;

void push(node **head, char *str) {
    node *tmp = (node *)malloc(sizeof(node));
    strcpy(tmp->tag, str);
    tmp->level = 0;
    tmp->next = NULL;
    if (*head == NULL) {
        *head = tmp;
    } else {
        node *p = *head;
        while (p->next!= NULL) {
            p = p->next;
        }
        p->next = tmp;
    }
}

void pop(node **head) {
    if (*head == NULL) {
        return;
    }
    node *p = *head;
    *head = p->next;
    free(p);
}

void print_tree(node *root) {
    if (root == NULL) {
        return;
    }
    printf("%s: %d\n", root->tag, root->level);
    print_tree(root->next);
    free(root);
}

int main() {
    node *root = NULL;
    push(&root, "start");
    push(&root, "a");
    push(&root, "b");
    push(&root, "c");
    push(&root, "d");
    push(&root, "e");
    push(&root, "f");
    push(&root, "g");
    push(&root, "h");
    push(&root, "i");
    push(&root, "j");
    push(&root, "k");
    push(&root, "l");
    push(&root, "m");
    push(&root, "n");
    push(&root, "o");
    push(&root, "p");
    push(&root, "q");
    push(&root, "r");
    push(&root, "s");
    push(&root, "t");
    push(&root, "u");
    push(&root, "v");
    push(&root, "w");
    push(&root, "x");
    push(&root, "y");
    push(&root, "z");
    print_tree(root);
    pop(&root);
    print_tree(root);
    pop(&root);
    print_tree(root);
    pop(&root);
    print_tree(root);
    pop(&root);
    print_tree(root);
    pop(&root);
    print_tree(root);
    pop(&root);
    print_tree(root);
    pop(&root);
    print_tree(root);
    pop(&root);
    print_tree(root);
    pop(&root);
    print_tree(root);
    return 0;
}