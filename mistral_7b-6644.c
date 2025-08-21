//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKETS 10
#define SIZE 50

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* data[BUCKETS];
} HashTable;

int hash_function(int key) {
    return key % BUCKETS;
}

void create_hash_table(HashTable* hash_table) {
    for (int i = 0; i < BUCKETS; i++) {
        hash_table->data[i] = NULL;
    }
}

void insert_node(HashTable* hash_table, int key) {
    int bucket = hash_function(key);
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = key;

    if (hash_table->data[bucket] == NULL) {
        hash_table->data[bucket] = new_node;
    } else {
        Node* current = hash_table->data[bucket];
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void print_bucket(int bucket, HashTable hash_table) {
    Node* current = hash_table.data[bucket];
    printf("Bucket %d: ", bucket);
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

void decentralized_bucket_sort(int array[], int size) {
    HashTable hash_table;
    create_hash_table(&hash_table);

    for (int i = 0; i < size; i++) {
        int key = array[i];
        insert_node(&hash_table, key);
    }

    for (int i = 0; i < BUCKETS; i++) {
        printf("Bucket %d: ", i);
        print_bucket(i, hash_table);
    }

    int index = 0;
    for (int i = 0; i < BUCKETS; i++) {
        Node* current = hash_table.data[i];
        while (current != NULL) {
            array[index++] = current->data;
            current = current->next;
        }
    }
}

int main() {
    int array[SIZE] = {34, 23, 54, 12, 65, 33, 21, 66, 43, 27, 89, 19, 11, 72, 57};
    decentralized_bucket_sort(array, SIZE);

    printf("Sorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}