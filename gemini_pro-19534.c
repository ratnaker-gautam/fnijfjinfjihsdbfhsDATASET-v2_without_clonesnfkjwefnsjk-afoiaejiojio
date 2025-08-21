//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _node {
    char* email;
    struct _node* next;
} node;

typedef struct _list {
    struct _node* head;
    struct _node* tail;
} list;

void initList(list* l) {
    l->head = NULL;
    l->tail = NULL;
}

void clearList(list* l) {
    node* current = l->head;
    while (current) {
        node* next = current->next;
        free(current->email);
        free(current);
        current = next;
    }
    l->head = NULL;
    l->tail = NULL;
}

int addEmail(list* l, char* email) {
    node* new_node = malloc(sizeof(node));
    if (!new_node) {
        return -1;
    }
    new_node->email = strdup(email);
    if (!new_node->email) {
        free(new_node);
        return -1;
    }
    new_node->next = NULL;
    if (!l->head) {
        l->head = new_node;
    } else {
        l->tail->next = new_node;
    }
    l->tail = new_node;
    return 0;
}

void printList(list* l) {
    node* current = l->head;
    while (current) {
        printf("%s\n", current->email);
        current = current->next;
    }
}

int main() {
    list l;
    initList(&l);

    char* emails[] = {"john@example.com", "mary@example.com", "bob@example.com"};
    for (int i = 0; i < 3; i++) {
        addEmail(&l, emails[i]);
    }

    printList(&l);
    clearList(&l);

    return 0;
}