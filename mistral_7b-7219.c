//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define MAX_ELEMENTS 1000
#define MAX_BUCKETS 11
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))
typedef struct {
    int key;
    char *name;
} Element;
void swap(Element *a, Element *b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}
void calculate_index(int size, int max_buckets, Element *arr, int *indices) {
    int i;
    for (i = 0; i < size; i++) {
        indices[i] = (int) (floor((log10(abs(arr[i].key)) / log10(10) + 1) / max_buckets) * max_buckets);
    }
}
void bucket_sort(Element *arr, int size, int max_buckets) {
    int *indices = calloc(size, sizeof(int));
    int i, j, k;
    Element *buckets[MAX_BUCKETS];
    for (i = 0; i < MAX_BUCKETS; i++) {
        buckets[i] = calloc(MAX_ELEMENTS, sizeof(Element));
    }
    calculate_index(size, max_buckets, arr, indices);
    for (i = 0; i < size; i++) {
        buckets[indices[i]][k++] = arr[i];
    }
    for (i = 0; i < max_buckets; i++) {
        int sub_size = 0;
        for (j = 0; j < MAX_ELEMENTS; j++) {
            if (buckets[i][j].key == -1) {
                break;
            }
            if (buckets[i][j].key >= 0) {
                sub_size++;
            }
        }
        int start = 0;
        for (j = 0; j < sub_size; j++) {
            for (k = j; k < sub_size && buckets[i][k].key >= 0; k++) {
                if (buckets[i][k].key > buckets[i][k - 1].key) {
                    swap(&buckets[i][k], &buckets[i][k - 1]);
                }
            }
        }
        for (j = sub_size; j < MAX_ELEMENTS; j++) {
            free(buckets[i][j].name);
        }
        free(buckets[i]);
    }
    for (i = 0, k = 0; i < size; i++) {
        arr[i] = buckets[indices[i]][k++];
    }
    for (i = 0; i < MAX_BUCKETS; i++) {
        free(buckets[i]);
    }
    free(indices);
}
int main() {
    int size, i;
    Element arr[MAX_ELEMENTS] = {{-100, "First"}, {20, "Second"}, {3, "Third"}, {1000000, "Fourth"}, {15, "Fifth"}, {-2, "Sixth"}, {80, "Seventh"}, {5, "Eighth"}, {-5, "Ninth"}, {120, "Tenth"}};
    size = ARRAY_SIZE(arr);
    printf("Unsorted Array: \n");
    for (i = 0; i < size; i++) {
        printf("%d %s\n", arr[i].key, arr[i].name);
    }
    bucket_sort(arr, size, MAX_BUCKETS);
    printf("Sorted Array: \n");
    for (i = 0; i < size; i++) {
        printf("%d %s\n", arr[i].key, arr[i].name);
    }
    return 0;
}