//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUCKETS 10

typedef struct node {
    int data;
    struct node *next;
} node;

typedef struct bucket {
    node *head;
    node *tail;
} bucket;

int main() {
    int n, i, j;
    int *A, *B;
    bucket buckets[BUCKETS];

    // Initialize buckets
    for (i = 0; i < BUCKETS; i++) {
        buckets[i].head = NULL;
        buckets[i].tail = NULL;
    }

    // Read number of elements
    printf("Enter number of elements: ");
    scanf("%d", &n);

    // Allocate memory for arrays
    A = (int *)malloc(n * sizeof(int));
    B = (int *)malloc(n * sizeof(int));

    // Read array elements
    printf("Enter array elements:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &A[i]);
    }

    // Determine maximum element
    int max = A[0];
    for (i = 1; i < n; i++) {
        if (A[i] > max) {
            max = A[i];
        }
    }

    // Create empty buckets
    for (i = 0; i < n; i++) {
        int bucket_index = A[i] * BUCKETS / (max + 1);
        node *new_node = (node *)malloc(sizeof(node));
        new_node->data = A[i];
        new_node->next = NULL;

        if (buckets[bucket_index].head == NULL) {
            buckets[bucket_index].head = new_node;
            buckets[bucket_index].tail = new_node;
        } else {
            buckets[bucket_index].tail->next = new_node;
            buckets[bucket_index].tail = new_node;
        }
    }

    // Sort each bucket
    for (i = 0; i < BUCKETS; i++) {
        node *current = buckets[i].head;
        while (current != NULL) {
            node *next = current->next;
            while (next != NULL) {
                if (current->data > next->data) {
                    int temp = current->data;
                    current->data = next->data;
                    next->data = temp;
                }
                next = next->next;
            }
            current = current->next;
        }
    }

    // Concatenate buckets
    i = 0;
    for (j = 0; j < BUCKETS; j++) {
        node *current = buckets[j].head;
        while (current != NULL) {
            B[i++] = current->data;
            current = current->next;
        }
    }

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", B[i]);
    }
    printf("\n");

    // Free memory
    free(A);
    free(B);
    for (i = 0; i < BUCKETS; i++) {
        node *current = buckets[i].head;
        while (current != NULL) {
            node *next = current->next;
            free(current);
            current = next;
        }
    }

    return 0;
}