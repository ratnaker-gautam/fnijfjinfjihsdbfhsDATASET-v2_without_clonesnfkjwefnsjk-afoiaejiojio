//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
    int bucket;
} Element;

void bucketSort(Element *arr, int n) {
    int *buckets = (int *)calloc(n, sizeof(int));
    int *min_indices = (int *)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        buckets[arr[i].bucket]++;
    }

    for (int i = 0; i < n; i++) {
        if (buckets[arr[i].bucket] > 0) {
            min_indices[arr[i].bucket] = i;
            buckets[arr[i].bucket]--;
        }
    }

    for (int i = n - 1; i >= 0; i--) {
        if (buckets[arr[i].bucket] > 0) {
            Element temp = arr[i];
            arr[i] = arr[min_indices[arr[i].bucket]];
            arr[min_indices[arr[i].bucket]] = temp;
            min_indices[arr[i].bucket] = i;
            buckets[arr[i].bucket]++;
        }
    }

    free(buckets);
    free(min_indices);
}

int main() {
    int n = 10;
    int arr[] = {5, 2, 9, 1, 3, 6, 7, 4, 8, 0};
    Element elements[n];

    for (int i = 0; i < n; i++) {
        elements[i].value = arr[i];
        elements[i].bucket = i;
    }

    bucketSort(elements, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", elements[i].value);
    }

    return 0;
}