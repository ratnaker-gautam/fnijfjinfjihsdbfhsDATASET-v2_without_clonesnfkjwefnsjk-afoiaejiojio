//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char *tag;
    char *attr;
    char *value;
    struct node *next;
} node;

typedef struct {
    node *head;
    node *tail;
} list;

void init_list(list *lst) {
    lst->head = NULL;
    lst->tail = NULL;
}

void add_node(list *lst, char *tag, char *attr, char *value) {
    node *new_node = (node *)malloc(sizeof(node));
    new_node->tag = tag;
    new_node->attr = attr;
    new_node->value = value;
    new_node->next = NULL;

    if (lst->head == NULL) {
        lst->head = new_node;
        lst->tail = new_node;
    } else {
        lst->tail->next = new_node;
        lst->tail = new_node;
    }
}

void print_list(list *lst) {
    node *curr_node = lst->head;

    while (curr_node!= NULL) {
        printf("<%s", curr_node->tag);
        if (curr_node->attr!= NULL) {
            printf(" %s=\"%s\"", curr_node->attr, curr_node->value);
        }
        printf(">");
        curr_node = curr_node->next;
    }
}

void free_list(list *lst) {
    node *curr_node = lst->head;
    node *next_node;

    while (curr_node!= NULL) {
        next_node = curr_node->next;
        free(curr_node->tag);
        free(curr_node->attr);
        free(curr_node->value);
        free(curr_node);
        curr_node = next_node;
    }

    lst->head = NULL;
    lst->tail = NULL;
}

int main() {
    list lst;
    init_list(&lst);

    add_node(&lst, "html", NULL, NULL);
    add_node(&lst, "head", NULL, NULL);
    add_node(&lst, "title", NULL, "My Website");

    add_node(&lst, "body", NULL, NULL);
    add_node(&lst, "h1", NULL, "Welcome to my website!");
    add_node(&lst, "p", NULL, "This is a paragraph of text.");

    print_list(&lst);

    free_list(&lst);

    return 0;
}