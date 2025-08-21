//Code Llama-13B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Cyberpunk
/*
 * Cyberpunk Bucket Sort Implementation
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>

#define BUCKET_COUNT 10

typedef struct node {
    int data;
    struct node *next;
} node_t;

typedef struct bucket {
    node_t *head;
    node_t *tail;
} bucket_t;

void insert_node(bucket_t *buckets, int data) {
    int index = data % BUCKET_COUNT;
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->data = data;
    new_node->next = NULL;

    if (buckets[index].head == NULL) {
        buckets[index].head = new_node;
        buckets[index].tail = new_node;
    } else {
        buckets[index].tail->next = new_node;
        buckets[index].tail = new_node;
    }
}

void print_bucket(bucket_t *buckets) {
    for (int i = 0; i < BUCKET_COUNT; i++) {
        node_t *current = buckets[i].head;
        while (current != NULL) {
            printf("%d ", current->data);
            current = current->next;
        }
        printf("\n");
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    bucket_t buckets[BUCKET_COUNT];

    for (int i = 0; i < BUCKET_COUNT; i++) {
        buckets[i].head = NULL;
        buckets[i].tail = NULL;
    }

    for (int i = 0; i < 10; i++) {
        insert_node(buckets, arr[i]);
    }

    print_bucket(buckets);

    return 0;
}