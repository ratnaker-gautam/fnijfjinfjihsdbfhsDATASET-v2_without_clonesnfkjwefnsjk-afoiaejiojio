//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUCKETS 10

struct Node {
  int data;
  struct Node *next;
};

struct Bucket {
  struct Node *head;
  struct Node *tail;
};

void bucket_sort(int arr[], int n) {
  struct Bucket buckets[MAX_BUCKETS];

  // Initialize buckets
  for (int i = 0; i < MAX_BUCKETS; i++) {
    buckets[i].head = NULL;
    buckets[i].tail = NULL;
  }

  // Distribute elements into buckets
  for (int i = 0; i < n; i++) {
    int bucket_index = arr[i] / 10;
    struct Node *new_node = (struct Node *)malloc(sizeof(struct Node));
    new_node->data = arr[i];
    new_node->next = NULL;

    if (buckets[bucket_index].head == NULL) {
      buckets[bucket_index].head = new_node;
      buckets[bucket_index].tail = new_node;
    } else {
      buckets[bucket_index].tail->next = new_node;
      buckets[bucket_index].tail = new_node;
    }
  }

  // Sort elements in each bucket
  for (int i = 0; i < MAX_BUCKETS; i++) {
    struct Node *current = buckets[i].head;
    struct Node *previous = NULL;

    while (current) {
      if (!previous || current->data >= previous->data) {
        previous = current;
        current = current->next;
      } else {
        struct Node *temp = current->next;
        current->next = previous;
        previous->next = temp;
        current = temp;

        if (current == buckets[i].head) {
          buckets[i].head = previous;
        }
      }
    }
  }

  // Concatenate buckets
  int index = 0;
  for (int i = 0; i < MAX_BUCKETS; i++) {
    struct Node *current = buckets[i].head;
    while (current) {
      arr[index++] = current->data;
      current = current->next;
    }
  }
}

int main() {
  int arr[] = {10, 5, 40, 30, 70, 60, 20, 80, 90};
  int n = sizeof(arr) / sizeof(arr[0]);

  bucket_sort(arr, n);

  printf("Sorted array: ");
  for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
  }

  printf("\n");

  return 0;
}