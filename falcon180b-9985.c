//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

typedef struct {
    int data;
    int index;
} Element;

void bucketSort(Element arr[], int n) {
    int i, j, k, max_val = arr[0].data;
    Element temp;

    for (i = 0; i < n; i++) {
        if (arr[i].data > max_val)
            max_val = arr[i].data;
    }

    int bucket_size = max_val / n + 1;
    Element *bucket[MAX_SIZE];

    for (i = 0; i < MAX_SIZE; i++) {
        bucket[i] = (Element *) malloc(n * sizeof(Element));
    }

    for (i = 0; i < n; i++) {
        k = arr[i].data / bucket_size;
        bucket[k][j++] = arr[i];
    }

    for (i = 0; i < n; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (bucket[j][0].data == arr[i].data) {
                temp = bucket[j][0];
                bucket[j][0] = bucket[j][--k];
                bucket[j][k] = temp;
                break;
            }
        }
    }

    for (i = 0; i < n; i++) {
        arr[i] = bucket[arr[i].data / bucket_size][0];
    }
}

int main() {
    Element arr[] = {{3, 0}, {2, 1}, {1, 2}, {0, 3}};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Before sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i].data);
    }

    bucketSort(arr, n);

    printf("\nAfter sorting:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i].data);
    }

    return 0;
}