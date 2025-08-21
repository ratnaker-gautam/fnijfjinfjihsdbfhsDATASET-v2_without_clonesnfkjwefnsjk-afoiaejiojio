//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
  int value;
  struct node *next;
} node;

static void insert(node **bucket, int value) {
  node *new_node = malloc(sizeof(node));
  new_node->value = value;
  new_node->next = NULL;

  if (*bucket == NULL) {
    *bucket = new_node;
    return;
  }

  node *current = *bucket;
  while (current->next != NULL) {
    current = current->next;
  }
  current->next = new_node;
}

static void print_bucket(node *bucket) {
  while (bucket != NULL) {
    printf("%d ", bucket->value);
    bucket = bucket->next;
  }
  printf("\n");
}

void bucket_sort(int *array, int size, int num_buckets) {
  // Create buckets
  node **buckets = malloc(sizeof(node *) * num_buckets);
  for (int i = 0; i < num_buckets; i++) {
    buckets[i] = NULL;
  }

  // Insert elements into buckets
  for (int i = 0; i < size; i++) {
    int bucket_index = (array[i] * num_buckets) / size;
    insert(&buckets[bucket_index], array[i]);
  }

  // Sort elements in each bucket
  for (int i = 0; i < num_buckets; i++) {
    node *current = buckets[i];
    while (current != NULL) {
      current = current->next;
    }
  }

  // Copy elements back into the original array
  int index = 0;
  for (int i = 0; i < num_buckets; i++) {
    node *current = buckets[i];
    while (current != NULL) {
      array[index++] = current->value;
      current = current->next;
    }
  }

  // Free the buckets
  for (int i = 0; i < num_buckets; i++) {
    node *current = buckets[i];
    while (current != NULL) {
      node *next = current->next;
      free(current);
      current = next;
    }
  }
  free(buckets);
}

int main() {
  int size = 10;
  int array[] = {5, 3, 1, 7, 4, 2, 8, 6, 9, 0};

  printf("Bucket Sort:\n");
  printf("Original array: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");

  int num_buckets = 5;
  bucket_sort(array, size, num_buckets);

  printf("Sorted array: ");
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");

  return 0;
}