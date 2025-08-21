//Gemma-7B DATASET v1.0 Category: Memory management ; Style: paranoid
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_ALLOCATIONS 1024

typedef struct Node {
    struct Node* next;
    void* data;
    char flag;
} Node;

Node* head = NULL;
Node* tail = NULL;

void* allocate(int size) {
    if (head == NULL) {
        head = tail = malloc(sizeof(Node));
        head->next = NULL;
        head->data = malloc(size);
        head->flag = 0;
    } else {
        tail = tail->next = malloc(sizeof(Node));
        tail->next = NULL;
        tail->data = malloc(size);
        tail->flag = 0;
    }

    return tail->data;
}

void free(void* ptr) {
    Node* current = head;

    while (current) {
        if (current->data == ptr) {
            free(current);
            current = head;
        } else {
            current = current->next;
        }
    }

    return;
}

int main() {
    allocate(10);
    allocate(20);
    allocate(30);

    free(allocate(40));

    return 0;
}