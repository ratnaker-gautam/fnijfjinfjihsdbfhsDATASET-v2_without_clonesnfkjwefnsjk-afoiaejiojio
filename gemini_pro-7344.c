//GEMINI-pro DATASET v1.0 Category: Bucket Sort Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct bucket {
  int value;
  struct bucket *next;
} bucket;

typedef struct bucket_list {
  bucket *head;
  bucket *tail;
  int size;
} bucket_list;

void insert_bucket(bucket_list *list, int value) {
  bucket *new_bucket = (bucket *)malloc(sizeof(bucket));
  new_bucket->value = value;
  new_bucket->next = NULL;

  if (list->head == NULL) {
    list->head = new_bucket;
    list->tail = new_bucket;
  } else {
    list->tail->next = new_bucket;
    list->tail = new_bucket;
  }

  list->size++;
}

void sort_buckets(bucket_list *list) {
  bucket *current = list->head;
  bucket *next;

  while (current != NULL) {
    next = current->next;

    while (next != NULL) {
      if (current->value > next->value) {
        int temp = current->value;
        current->value = next->value;
        next->value = temp;
      }

      next = next->next;
    }

    current = current->next;
  }
}

void merge_buckets(bucket_list **buckets, int num_buckets) {
  bucket_list *new_list = (bucket_list *)malloc(sizeof(bucket_list));
  new_list->head = NULL;
  new_list->tail = NULL;
  new_list->size = 0;

  for (int i = 0; i < num_buckets; i++) {
    bucket *current = buckets[i]->head;

    while (current != NULL) {
      insert_bucket(new_list, current->value);
      current = current->next;
    }
  }

  for (int i = 0; i < num_buckets; i++) {
    free(buckets[i]);
  }

  free(buckets);

  *buckets = new_list;
}

void bucket_sort(int *array, int size) {
  int max_value = array[0];
  int min_value = array[0];

  for (int i = 1; i < size; i++) {
    if (array[i] > max_value) {
      max_value = array[i];
    }

    if (array[i] < min_value) {
      min_value = array[i];
    }
  }

  int range = max_value - min_value + 1;
  int num_buckets = (int)sqrt(size);

  bucket_list **buckets = (bucket_list **)malloc(sizeof(bucket_list *) * num_buckets);

  for (int i = 0; i < num_buckets; i++) {
    buckets[i] = (bucket_list *)malloc(sizeof(bucket_list));
    buckets[i]->head = NULL;
    buckets[i]->tail = NULL;
    buckets[i]->size = 0;
  }

  for (int i = 0; i < size; i++) {
    int bucket_index = (array[i] - min_value) / range;
    insert_bucket(buckets[bucket_index], array[i]);
  }

  for (int i = 0; i < num_buckets; i++) {
    sort_buckets(buckets[i]);
  }

  merge_buckets(buckets, num_buckets);

  bucket *current = (*buckets)->head;

  int i = 0;

  while (current != NULL) {
    array[i++] = current->value;
    current = current->next;
  }

  free(*buckets);
}

int main() {
  int array[] = {10, 5, 8, 2, 7, 4, 9, 3, 6, 1};
  int size = sizeof(array) / sizeof(array[0]);

  printf("Unsorted array: \n");
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }

  printf("\n");

  bucket_sort(array, size);

  printf("Sorted array: \n");
  for (int i = 0; i < size; i++) {
    printf("%d ", array[i]);
  }

  printf("\n");

  return 0;
}