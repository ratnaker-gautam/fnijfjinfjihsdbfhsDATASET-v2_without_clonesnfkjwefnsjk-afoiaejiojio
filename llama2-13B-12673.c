//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAGIC_NUMBER 42

struct node {
    int data;
    struct node *next;
};

struct list {
    struct node *head;
};

void* mem_alloc(size_t size) {
    void* mem = malloc(size);
    if (mem == NULL) {
        printf("Error: Could not allocate memory\n");
        exit(EXIT_FAILURE);
    }
    return mem;
}

void mem_free(void* mem) {
    free(mem);
}

struct list* list_create() {
    struct list* list = mem_alloc(sizeof(struct list));
    list->head = NULL;
    return list;
}

void list_insert(struct list* list, int data) {
    struct node* node = mem_alloc(sizeof(struct node));
    node->data = data;
    node->next = list->head;
    list->head = node;
}

void list_remove(struct list* list, int data) {
    struct node* current = list->head;
    struct node* previous = NULL;

    while (current != NULL) {
        if (current->data == data) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            mem_free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

int main() {
    struct list* list = list_create();
    list_insert(list, 1);
    list_insert(list, 2);
    list_insert(list, 3);
    list_remove(list, 2);
    list_remove(list, 3);
    list_insert(list, 4);

    while (list->head != NULL) {
        printf("%d ", list->head->data);
        list->head = list->head->next;
    }
    printf("\n");

    list_free(list);
    return 0;
}

void list_free(struct list* list) {
    struct node* current = list->head;
    while (current != NULL) {
        struct node* next = current->next;
        mem_free(current);
        current = next;
    }
    list->head = NULL;
}