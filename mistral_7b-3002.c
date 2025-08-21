//MISTRAL-7B DATASET v1.0 Category: Performance-Critical Component ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 1000000
#define BLOCK_SIZE 64

typedef struct {
    int key;
    struct node *next;
} node;

node *hash_table[SIZE];

int hash_func(int key) {
    return key % SIZE;
}

void insert(int key) {
    node *new_node = malloc(sizeof(node));
    new_node->key = key;
    new_node->next = NULL;

    int index = hash_func(key);
    node *temp = hash_table[index];

    if (temp == NULL) {
        hash_table[index] = new_node;
    } else {
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

int search(int key) {
    int index = hash_func(key);
    node *temp = hash_table[index];

    while (temp != NULL) {
        if (temp->key == key) {
            return 1;
        }
        temp = temp->next;
    }

    return 0;
}

void generate_random_numbers(int *arr, int size) {
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        arr[i] = rand();
    }
}

void print_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[SIZE];

    generate_random_numbers(arr, SIZE);

    clock_t start = clock();

    for (int i = 0; i < SIZE; i++) {
        insert(arr[i]);
    }

    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Time taken: %f seconds\n", time_taken);

    int key = arr[SIZE / 2];

    if (search(key)) {
        printf("Key %d found in the hash table\n", key);
    } else {
        printf("Key %d not found in the hash table\n", key);
    }

    free(hash_table);

    return 0;
}