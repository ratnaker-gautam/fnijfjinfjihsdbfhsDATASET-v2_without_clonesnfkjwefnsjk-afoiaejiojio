//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define MAX_VAL 1000
#define BUCKET_COUNT 10

struct Node {
    int data;
    struct Node* next;
};

struct Bucket {
    struct Node* head;
};

void initializeBuckets(struct Bucket* buckets) {
    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i].head = NULL;
    }
}

void insertNode(struct Bucket* bucket, int value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = bucket->head;
    bucket->head = newNode;
}

void sortBucket(struct Bucket* bucket) {
    if (!bucket->head) return; // No need to sort an empty bucket
    // Simple bubble sort for the linked list
    for (struct Node* i = bucket->head; i != NULL; i = i->next) {
        for (struct Node* j = bucket->head; j->next != NULL; j = j->next) {
            if (j->data > j->next->data) {
                int temp = j->data;
                j->data = j->next->data;
                j->next->data = temp;
            }
        }
    }
}

void printBucket(struct Bucket* bucket) {
    printf("[ ");
    for (struct Node* current = bucket->head; current != NULL; current = current->next) {
        printf("%d ", current->data);
    }
    printf("]\n");
}

void freeBucket(struct Bucket* bucket) {
    struct Node* current = bucket->head;
    struct Node* nextNode;
    while (current != NULL) {
        nextNode = current->next;
        free(current);
        current = nextNode;
    }
}

void bucketSort(int arr[], int n) {
    struct Bucket buckets[BUCKET_COUNT];
    
    initializeBuckets(buckets);
    
    // Distributing input numbers into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (arr[i] * BUCKET_COUNT) / (MAX_VAL + 1);
        insertNode(&buckets[bucketIndex], arr[i]);
    }

    // Sorting each bucket
    for (int i = 0; i < BUCKET_COUNT; i++) {
        sortBucket(&buckets[i]);
        printBucket(&buckets[i]);
    }

    // Collecting sorted elements back to arr
    int index = 0;
    for (int i = 0; i < BUCKET_COUNT; i++) {
        struct Node* current = buckets[i].head;
        while (current != NULL) {
            arr[index++] = current->data;
            current = current->next;
        }
        freeBucket(&buckets[i]); // Free used bucket space
    }
}

int main() {
    int arr[] = {42, 32, 46, 54, 73, 19, 27, 56, 85, 12, 99, 77, 23, 67, 8};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bucketSort(arr, n);

    printf("After sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    return 0;
}