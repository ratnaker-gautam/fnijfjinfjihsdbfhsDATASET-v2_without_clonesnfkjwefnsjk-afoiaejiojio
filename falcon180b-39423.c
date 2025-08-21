//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct node {
    void *data;
    size_t size;
    struct node *next;
} Node;

Node *head = NULL;

void init() {
    head = NULL;
}

void *malloc(size_t size) {
    Node *new_node = (Node*)malloc(sizeof(Node));
    new_node->data = malloc(size);
    new_node->size = size;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
    } else {
        Node *curr_node = head;
        while (curr_node->next!= NULL) {
            curr_node = curr_node->next;
        }
        curr_node->next = new_node;
    }

    return new_node->data;
}

void free(void *ptr) {
    Node *curr_node = head;
    while (curr_node!= NULL && curr_node->data!= ptr) {
        curr_node = curr_node->next;
    }

    if (curr_node == NULL) {
        printf("Error: Trying to free invalid pointer\n");
        return;
    }

    free(curr_node->data);
    free(curr_node);

    if (head == curr_node) {
        head = head->next;
    }
}

int main() {
    init();

    char *str1 = (char*)malloc(10);
    strcpy(str1, "Hello");

    int *arr1 = (int*)malloc(5 * sizeof(int));
    for (int i = 0; i < 5; i++) {
        arr1[i] = i;
    }

    char *str2 = (char*)malloc(20);
    strcpy(str2, "World");

    int *arr2 = (int*)malloc(10 * sizeof(int));
    for (int i = 0; i < 10; i++) {
        arr2[i] = i;
    }

    printf("String 1: %s\n", str1);
    printf("Array 1: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr1[i]);
    }
    printf("\n");

    printf("String 2: %s\n", str2);
    printf("Array 2: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr2[i]);
    }
    printf("\n");

    free(str1);
    free(arr1);

    printf("\n");

    free(str2);
    free(arr2);

    return 0;
}