//MISTRAL-7B DATASET v1.0 Category: Bucket Sort Implementation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 10
#define BUCKET_SIZE 5

typedef struct Bucket {
    int top;
    int data[BUCKET_SIZE];
} Bucket;

void print_array(int arr[], int size) {
    int i;
    printf("Array elements are:\n");
    for (i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

void get_bucket(int arr[], int size, Bucket buckets[]) {
    int i, bucket_num;
    for (i = 0; i < size; i++) {
        bucket_num = arr[i] / BUCKET_SIZE;
        if (buckets[bucket_num].top >= BUCKET_SIZE) {
            buckets[bucket_num].top++;
            printf("Bucket %d overflowed!\n", bucket_num);
            exit(EXIT_FAILURE);
        }
        buckets[bucket_num].data[buckets[bucket_num].top] = arr[i];
    }
}

void merge(Bucket buckets[], int start, int mid, int end) {
    int i, j, k;
    int size_left = mid - start + 1;
    int size_right = end - mid;

    int L[size_left], R[size_right];

    for (i = 0; i < size_left; i++)
        L[i] = buckets[start + i].data[buckets[start + i].top--];

    for (j = 0; j < size_right; j++)
        R[j] = buckets[mid + 1 + j].data[buckets[mid + 1 + j].top--];

    i = 0;
    j = 0;
    k = start;

    while (i < size_left && j < size_right) {
        if (L[i] <= R[j]) {
            buckets[k].data[buckets[k].top++] = L[i];
            i++;
        } else {
            buckets[k].data[buckets[k].top++] = R[j];
            j++;
        }
        k++;
    }

    while (i < size_left) {
        buckets[k].data[buckets[k].top++] = L[i];
        i++;
        k++;
    }

    while (j < size_right) {
        buckets[k].data[buckets[k].top++] = R[j];
        j++;
        k++;
    }
}

void sort_buckets(Bucket buckets[], int size) {
    int i;

    for (i = 0; i < size; i++)
        if (buckets[i].top) {
            int mid = i + (i < size - 1 ? 1 : 0);
            if (buckets[i].top >= BUCKET_SIZE) {
                merge(buckets, i, mid, i + BUCKET_SIZE - 1);
                i = i + BUCKET_SIZE - 1;
            }
        }
}

int main() {
    int arr[SIZE], i;
    Bucket buckets[SIZE];

    srand(time(NULL));

    for (i = 0; i < SIZE; i++)
        arr[i] = rand() % 20;

    printf("Unsorted array:\n");
    print_array(arr, SIZE);

    get_bucket(arr, SIZE, buckets);
    sort_buckets(buckets, SIZE);

    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++)
        printf("%d ", buckets[i].data[buckets[i].top]);

    return 0;
}