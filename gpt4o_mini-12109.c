//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// Define the number of buckets
#define BUCKET_COUNT 10

// Structure to define a bucket for linked list implementation
struct Node {
    float value;
    struct Node* next;
};

// Function to create a new node
struct Node* createNode(float value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

// Function to insert a value into a linked list bucket
void insertSorted(struct Node** head, float value) {
    struct Node* newNode = createNode(value);
    struct Node* current;

    // If the bucket is empty or the value is less than the head value
    if (*head == NULL || (*head)->value >= value) {
        newNode->next = *head;
        *head = newNode;
    } else {
        // Locate the bucket position to insert the new value
        current = *head;
        while (current->next != NULL && current->next->value < value) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
}

// Function to perform bucket sort
void bucketSort(float array[], int n) {
    // Create buckets (linked lists)
    struct Node** buckets = (struct Node**)malloc(BUCKET_COUNT * sizeof(struct Node*));
    
    // Initialize the buckets
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i] = NULL;
    }

    // Distribute the input values into the buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (int)(array[i] * BUCKET_COUNT);
        // Ensure the index does not exceed bounds
        if (bucketIndex >= BUCKET_COUNT) {
            bucketIndex = BUCKET_COUNT - 1;
        }
        insertSorted(&buckets[bucketIndex], array[i]);
    }
    
    // Collect values from the buckets back into the original array
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        struct Node* current = buckets[i];
        while (current != NULL) {
            array[index++] = current->value;
            struct Node* temp = current;
            current = current->next;
            free(temp);
        }
    }

    // Free the allocated memory for the buckets
    free(buckets);
}

// Function to print the array
void printArray(float array[], int size) {
    printf("Sorted Array: ");
    for (int i = 0; i < size; i++) {
        printf("%.2f ", array[i]);
    }
    printf("\n");
}

int main() {
    printf("Welcome to the Grateful Bucket Sort Program!\n");
    printf("Let's organize your array with gratitude...\n");

    float array[] = {0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.23, 0.68};
    int n = sizeof(array) / sizeof(array[0]);

    printf("Original Array: ");
    printArray(array, n);

    // Perform bucket sort
    bucketSort(array, n);

    // Print the sorted array
    printArray(array, n);

    printf("Thank you for allowing me to sort your array! Have a wonderful day!\n");
    return 0;
}