//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUCKETS 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Bucket {
    Node* head;
} Bucket;

void init_bucket(Bucket* buckets) {
    int i;
    for (i = 0; i < MAX_BUCKETS; i++) {
        buckets[i].head = NULL;
    }
}

void insert_node(Node** head_ref, int new_data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = new_data;
    new_node->next = (*head_ref);
    (*head_ref) = new_node;
}

int get_bucket_index(int value) {
    return value % MAX_BUCKETS;
}

void bucket_sort(int arr[], int n) {
    Bucket buckets[MAX_BUCKETS];
    int i;

    init_bucket(buckets);

    for (i = 0; i < n; i++) {
        int bucket_index = get_bucket_index(arr[i]);
        Node* new_node = (Node*)malloc(sizeof(Node));
        new_node->data = arr[i];
        new_node->next = buckets[bucket_index].head;
        buckets[bucket_index].head = new_node;
    }

    int index = 0;
    for (i = 0; i < MAX_BUCKETS; i++) {
        Node* current = buckets[i].head;
        while (current != NULL) {
            arr[index++] = current->data;
            current = current->next;
        }
    }
}

void print_array(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = {64, 34, 25, 12, 22, 11, 11};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucket_sort(arr, n);

    printf("Sorted array: \n");
    print_array(arr, n);

    return 0;
}