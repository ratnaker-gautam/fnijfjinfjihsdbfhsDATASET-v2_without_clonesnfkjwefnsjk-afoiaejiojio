//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: mathematical
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define MAX 100

void bucket_sort(int arr[], int n) {
    int i, j, k, max_val, min_val, range, index, *bucket[MAX];
    for(i = 0; i < n; i++) {
        if(arr[i] < 0) {
            arr[i] = -arr[i];
        }
    }
    max_val = arr[0];
    min_val = arr[0];
    for(i = 1; i < n; i++) {
        if(arr[i] > max_val) {
            max_val = arr[i];
        }
        if(arr[i] < min_val) {
            min_val = arr[i];
        }
    }
    range = max_val - min_val;
    for(i = 0; i < n; i++) {
        index = (arr[i] - min_val) * MAX / range;
        if(index == MAX) {
            index = MAX - 1;
        }
        bucket[index] = &arr[i];
    }
    for(i = 0; i < MAX; i++) {
        if(bucket[i]!= NULL) {
            for(j = i; j < MAX; j++) {
                if(bucket[j]!= NULL) {
                    if(*bucket[j] < *bucket[i]) {
                        k = *bucket[i];
                        *bucket[i] = *bucket[j];
                        *bucket[j] = k;
                    }
                }
            }
        }
    }
    for(i = 0; i < n; i++) {
        arr[i] = *bucket[i * MAX / n];
    }
}

int main() {
    int arr[] = { -5, 2, 7, 9, -1, -2 };
    int n = sizeof(arr) / sizeof(arr[0]);
    bucket_sort(arr, n);
    printf("Sorted Array: ");
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}