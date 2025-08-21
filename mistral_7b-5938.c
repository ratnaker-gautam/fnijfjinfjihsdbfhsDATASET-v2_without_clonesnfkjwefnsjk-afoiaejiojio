//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

// Happy colors for debugging
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define RESET "\033[0m"

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct Bucket {
    Node* head;
    int capacity;
    int count;
} Bucket;

void print_array(const char* message, int* arr, int size) {
    printf(message);
    for (int i = 0; i < size; ++i) {
        printf(CYAN "%d" RESET, arr[i]);
        if (i != size - 1) {
            printf(GREEN " <- " RESET);
        }
    }
    printf("\n");
}

void init_bucket(Bucket* bucket, int capacity) {
    bucket->head = NULL;
    bucket->capacity = capacity;
    bucket->count = 0;
}

int hash_function(int key, int table_size) {
    return key % table_size;
}

bool is_full(Bucket* bucket) {
    return bucket->count == bucket->capacity;
}

void add_to_bucket(Bucket* bucket, int data) {
    Node* new_node = malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = bucket->head;
    bucket->head = new_node;
    ++bucket->count;
}

void remove_from_bucket(Bucket* bucket, int data) {
    if (bucket->head == NULL) {
        printf("%sError: Empty bucket.\n%s", RED, RESET);
        return;
    }

    if (bucket->head->data == data) {
        Node* temp = bucket->head;
        bucket->head = bucket->head->next;
        free(temp);
        --bucket->count;
        return;
    }

    Node* current = bucket->head;
    while (current->next != NULL && current->next->data != data) {
        current = current->next;
    }

    if (current->next == NULL) {
        printf("%sError: Data not found in bucket.\n%s", RED, RESET);
        return;
    }

    Node* temp = current->next;
    current->next = current->next->next;
    free(temp);
    --bucket->count;
}

void bucket_sort(int* arr, int size, int table_size) {
    Bucket* buckets = malloc(table_size * sizeof(Bucket));

    for (int i = 0; i < table_size; ++i) {
        init_bucket(&buckets[i], table_size);
    }

    for (int i = 0; i < size; ++i) {
        int bucket_index = hash_function(arr[i], table_size);
        add_to_bucket(&buckets[bucket_index], arr[i]);
    }

    int index = 0;
    for (int i = 0; i < table_size; ++i) {
        if (buckets[i].count > 0) {
            Node* current = buckets[i].head;
            arr[index++] = current->data;
            remove_from_bucket(&buckets[i], current->data);
        }
    }

    free(buckets);
}

int main() {
    int arr[] = {12, 3, 5, 22, 11, 1, 20, 15};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original Array:\n");
    print_array("Arr: ", arr, size);

    int table_size = 5;
    bucket_sort(arr, size, table_size);

    printf("Sorted Array:\n");
    print_array("Arr: ", arr, size);

    return 0;
}