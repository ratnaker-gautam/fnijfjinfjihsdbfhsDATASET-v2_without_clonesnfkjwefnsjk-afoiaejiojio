//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUCKETS 10
#define INCREMENT 10

typedef struct Node {
    int value;
    struct Node* next;
} Node;

typedef struct Bucket {
    Node* head;
} Bucket;

void initBuckets(Bucket* buckets, int numBuckets) {
    for (int i = 0; i < numBuckets; i++) {
        buckets[i].head = NULL;
    }
}

void insertIntoBucket(Bucket* bucket, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;

    if (!bucket->head || bucket->head->value >= value) {
        newNode->next = bucket->head;
        bucket->head = newNode;
    } else {
        Node* current = bucket->head;
        while (current->next && current->next->value < value) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
}

void freeBucket(Bucket* bucket) {
    Node* current = bucket->head;
    while (current) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
    bucket->head = NULL;
}

void bucketSort(int* array, int size) {
    if (size <= 0) return;

    Bucket buckets[MAX_BUCKETS];
    initBuckets(buckets, MAX_BUCKETS);
    
    // Find the minimum and maximum value in the array
    int minValue = array[0];
    int maxValue = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] < minValue) minValue = array[i];
        if (array[i] > maxValue) maxValue = array[i];
    }

    // Calculate the range of the values
    int range = maxValue - minValue + 1;
    int bucketCount = range / INCREMENT + ((range % INCREMENT) ? 1 : 0);

    // Distribute the elements into the buckets
    for (int i = 0; i < size; i++) {
        int bucketIndex = (array[i] - minValue) / INCREMENT;
        if (bucketIndex >= bucketCount) bucketIndex = bucketCount - 1; // Handle the maximum case
        insertIntoBucket(&buckets[bucketIndex], array[i]);
    }

    // Collect the elements back to the original array
    int index = 0;
    for (int i = 0; i < bucketCount; i++) {
        Node* current = buckets[i].head;
        while (current) {
            array[index++] = current->value;
            current = current->next;
        }
        freeBucket(&buckets[i]); // Free bucket after use
    }
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int array[] = {29, 25, 3, 49, 9, 37, 21, 43};
    int size = sizeof(array) / sizeof(array[0]);

    printf("Unsorted Array: ");
    printArray(array, size);

    bucketSort(array, size);

    printf("Sorted Array: ");
    printArray(array, size);

    return 0;
}