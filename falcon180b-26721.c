//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *str;
    size_t len;
} string_t;

int compare(const void *a, const void *b) {
    const string_t *s1 = a;
    const string_t *s2 = b;

    return strcmp(s1->str, s2->str);
}

void swap(string_t *a, string_t *b) {
    string_t temp = *a;
    *a = *b;
    *b = temp;
}

void bucket_sort(string_t *arr, size_t n) {
    string_t *buckets[MAX_SIZE] = {0};
    size_t bucket_count = 0;

    for (size_t i = 0; i < n; i++) {
        size_t hash = arr[i].len % MAX_SIZE;
        if (buckets[hash] == NULL) {
            buckets[hash] = malloc(sizeof(string_t));
            buckets[hash]->len = 0;
        }
        strcat(buckets[hash]->str, arr[i].str);
        buckets[hash]->len++;
        bucket_count++;
    }

    qsort(arr, n, sizeof(string_t), compare);

    for (size_t i = 0; i < n; i++) {
        size_t hash = arr[i].len % MAX_SIZE;
        strcat(buckets[hash]->str, arr[i].str);
        buckets[hash]->len++;
    }

    for (size_t i = 0; i < MAX_SIZE; i++) {
        if (buckets[i]!= NULL) {
            for (size_t j = 0; j < bucket_count; j++) {
                if (strcmp(arr[j].str, buckets[i]->str) == 0) {
                    swap(&arr[j], &arr[--bucket_count]);
                    break;
                }
            }
        }
    }
}

int main() {
    string_t arr[] = {{"apple"}, {"banana"}, {"cherry"}, {"date"}, {"elderberry"}};
    size_t n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (size_t i = 0; i < n; i++) {
        printf("%s\n", arr[i].str);
    }

    bucket_sort(arr, n);

    printf("\nAfter sorting:\n");
    for (size_t i = 0; i < n; i++) {
        printf("%s\n", arr[i].str);
    }

    return 0;
}