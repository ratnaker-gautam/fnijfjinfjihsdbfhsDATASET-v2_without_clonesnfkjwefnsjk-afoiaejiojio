//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUM_BUCKETS 10
#define MAX_NUM_ELEMENTS 100
#define ELEMENT_RANGE 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Bucket {
    Node* head;
} Bucket;

void initialize_bucket(Bucket* bucket) {
    bucket->head = NULL;
}

void insert_in_bucket(Bucket* bucket, int value) {
    Node* new_node = (Node*) malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = bucket->head;
    bucket->head = new_node;
}

void print_bucket(Bucket* bucket) {
    Node* current = bucket->head;
    while (current) {
        printf("%d ", current->data);
        current = current->next;
    }
}

void empty_bucket(Bucket* bucket) {
    Node* current = bucket->head;
    Node* temp = NULL;
    while (current) {
        temp = current;
        current = current->next;
        free(temp);
    }
    bucket->head = NULL;
}

void surrealist_bucket_sort(int* array, int n) {
    Bucket buckets[MAX_NUM_BUCKETS];

    for (int i = 0; i < MAX_NUM_BUCKETS; ++i) {
        initialize_bucket(&buckets[i]);
    }

    // Madness is a slippery slope; let's assign elements to buckets
    for (int i = 0; i < n; ++i) {
        int index = (array[i] * MAX_NUM_BUCKETS) / ELEMENT_RANGE;
        if (index >= MAX_NUM_BUCKETS) {
            index = MAX_NUM_BUCKETS - 1;
        }
        insert_in_bucket(&buckets[index], array[i]);
    }

    // Plunge into the abyss of surreal sorting
    int idx = 0;
    for (int i = 0; i < MAX_NUM_BUCKETS; ++i) {
        printf("Bucket %d: ", i);
        print_bucket(&buckets[i]);
        printf("\n");

        // Descend into madness and extract sorted elements, reversed
        Node* current = buckets[i].head;
        while (current) {
            array[idx++] = current->data; // Here lies the past, arranged in the present
            current = current->next;
        }

        empty_bucket(&buckets[i]); // Release their spirits into the ether
    }
}

int main() {
    srand(time(NULL));
    int array[MAX_NUM_ELEMENTS];
    int n = 0;

    // Populate the array with surreal elements of chaos
    for (int i = 0; i < MAX_NUM_ELEMENTS; ++i) {
        array[i] = rand() % ELEMENT_RANGE; // Where reality and fantasy convene
        n++;
    }

    printf("Original Array:\n");
    for (int i = 0; i < n; ++i) {
        printf("%d ", array[i]);
    }
    printf("\n");

    surrealist_bucket_sort(array, n);

    printf("Sorted Array (like a dream unspooling):\n");
    for (int i = 0; i < n; ++i) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}