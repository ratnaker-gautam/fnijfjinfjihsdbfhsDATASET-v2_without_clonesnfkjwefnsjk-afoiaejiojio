//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    int data;
    struct node *next;
} node;

typedef struct list {
    node *head;
    node *tail;
    int size;
} list;

list *create_list() {
    list *l = malloc(sizeof(list));
    l->head = l->tail = NULL;
    l->size = 0;
    return l;
}

void insert_at_head(list *l, int data) {
    node *n = malloc(sizeof(node));
    n->data = data;
    n->next = l->head;
    l->head = n;
    if (l->tail == NULL)
        l->tail = n;
    l->size++;
}

void insert_at_tail(list *l, int data) {
    node *n = malloc(sizeof(node));
    n->data = data;
    n->next = NULL;
    if (l->tail != NULL)
        l->tail->next = n;
    else
        l->head = n;
    l->tail = n;
    l->size++;
}

void insert_at_index(list *l, int index, int data) {
    if (index < 0 || index > l->size)
        return;
    node *n = malloc(sizeof(node));
    n->data = data;
    if (index == 0)
        insert_at_head(l, data);
    else if (index == l->size)
        insert_at_tail(l, data);
    else {
        node *prev = l->head;
        for (int i = 0; i < index - 1; i++)
            prev = prev->next;
        n->next = prev->next;
        prev->next = n;
        l->size++;
    }
}

void delete_at_head(list *l) {
    if (l->head == NULL)
        return;
    node *n = l->head;
    l->head = n->next;
    if (l->head == NULL)
        l->tail = NULL;
    free(n);
    l->size--;
}

void delete_at_tail(list *l) {
    if (l->tail == NULL)
        return;
    node *prev = NULL;
    node *n = l->head;
    while (n->next != NULL) {
        prev = n;
        n = n->next;
    }
    if (prev == NULL)
        l->head = l->tail = NULL;
    else
        prev->next = NULL;
    free(n);
    l->size--;
}

void delete_at_index(list *l, int index) {
    if (index < 0 || index >= l->size)
        return;
    if (index == 0)
        delete_at_head(l);
    else if (index == l->size - 1)
        delete_at_tail(l);
    else {
        node *prev = l->head;
        for (int i = 0; i < index - 1; i++)
            prev = prev->next;
        node *n = prev->next;
        prev->next = n->next;
        free(n);
        l->size--;
    }
}

int get_size(list *l) {
    return l->size;
}

int get_at_index(list *l, int index) {
    if (index < 0 || index >= l->size)
        return -1;
    node *n = l->head;
    for (int i = 0; i < index; i++)
        n = n->next;
    return n->data;
}

void print_list(list *l) {
    node *n = l->head;
    while (n != NULL) {
        printf("%d ", n->data);
        n = n->next;
    }
    printf("\n");
}

int main() {
    list *l = create_list();

    insert_at_head(l, 1);
    insert_at_tail(l, 2);
    insert_at_index(l, 1, 3);

    print_list(l);  // 1 3 2

    delete_at_head(l);
    delete_at_tail(l);
    delete_at_index(l, 0);

    print_list(l);  // empty list

    return 0;
}