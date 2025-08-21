//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_VALUE 1000
#define BUCKET_COUNT 10

// Structure to represent a linked list node
struct Node {
    int data;
    struct Node* next;
};

// Function to create a new linked list node
struct Node* newNode(int data) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = data;
    node->next = NULL;
    return node;
}

// Function to insert a node at the beginning of a linked list
void insert(struct Node** head, int data) {
    struct Node* node = newNode(data);
    node->next = *head;
    *head = node;
}

// Function to perform insertion sort on a linked list
void sortedInsert(struct Node** head, int data) {
    struct Node* current;
    struct Node* node = newNode(data);
    
    // Insert at the beginning if the linked list is empty or
    // if the new data is smaller than the head data
    if (*head == NULL || (*head)->data >= data) {
        node->next = *head;
        *head = node;
    } else {
        current = *head;
        while (current->next != NULL && current->next->data < data) {
            current = current->next;
        }
        node->next = current->next;
        current->next = node;
    }
}

// Function to perform bucket sort
void bucketSort(int arr[], int n) {
    // Create buckets
    struct Node** buckets = (struct Node**)malloc(BUCKET_COUNT * sizeof(struct Node*));
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = NULL;
    }

    // Insert elements into buckets
    for (int i = 0; i < n; i++) {
        int index = arr[i] * BUCKET_COUNT / (MAX_VALUE + 1);
        insert(&buckets[index], arr[i]);
    }

    // Sort individual buckets and concatenate
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        struct Node* bucket = buckets[i];
        while (bucket != NULL) {
            arr[index++] = bucket->data;
            struct Node* temp = bucket;
            bucket = bucket->next;
            free(temp);
        }
    }

    free(buckets);
}

// Function to print an array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function to test the bucket sort implementation
int main() {
    int arr[] = {88, 56, 48, 67, 87, 99, 100, 3, 2, 1, 50, 10, 120, 43, 82};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array:\n");
    printArray(arr, n);
    
    bucketSort(arr, n);
    
    printf("Sorted array:\n");
    printArray(arr, n);
    
    return 0;
}