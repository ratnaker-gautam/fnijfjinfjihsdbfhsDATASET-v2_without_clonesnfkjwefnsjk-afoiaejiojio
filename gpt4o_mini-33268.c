//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100000
#define HASH_SIZE 200003

typedef struct Node {
    int key;
    struct Node* next;
} Node;

Node* hashTable[HASH_SIZE];

unsigned long hashFunction(int key) {
    return key % HASH_SIZE;
}

void insert(int key) {
    unsigned long index = hashFunction(key);
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    newNode->key = key;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

int search(int key) {
    unsigned long index = hashFunction(key);
    Node* current = hashTable[index];
    while (current != NULL) {
        if (current->key == key) {
            return 1; // Key found
        }
        current = current->next;
    }
    return 0; // Key not found
}

void cleanup() {
    for (int i = 0; i < HASH_SIZE; i++) {
        Node* current = hashTable[i];
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
        hashTable[i] = NULL;
    }
}

void generateRandomNumbers(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000; // Limit range to avoid collisions
    }
}

void timeFunction(void (*func)(int), int arr[], int size) {
    clock_t start = clock();
    for (int i = 0; i < size; i++) {
        func(arr[i]);
    }
    clock_t end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken: %f seconds\n", time_taken);
}

void insertNumbers(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        insert(arr[i]);
    }
}

void searchNumbers(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        search(arr[i]);
    }
}

int main() {
    srand(time(NULL));
    int arr[MAX_SIZE];

    generateRandomNumbers(arr, MAX_SIZE);
    
    printf("Inserting Numbers into Hash Table...\n");
    timeFunction(insertNumbers, arr, MAX_SIZE);

    printf("Searching Numbers in Hash Table...\n");
    timeFunction(searchNumbers, arr, MAX_SIZE);

    cleanup(); // Free allocated memory
    printf("Cleaned up allocated resources successfully.\n");
    return 0;
}