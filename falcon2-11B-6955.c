//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void bucketSort(int arr[], int n) {
    int min_val = INT_MAX, max_val = INT_MIN;
    int buckets[100]; // assuming maximum of 100 buckets
    int i, j, k;
    
    for (i = 0; i < n; i++) {
        if (arr[i] < min_val)
            min_val = arr[i];
        if (arr[i] > max_val)
            max_val = arr[i];
    }
    
    for (i = 0; i < 100; i++)
        buckets[i] = 0;
    
    for (i = 0; i < n; i++) {
        j = (arr[i] - min_val) / (max_val - min_val);
        if (j < 0 || j > 99) {
            printf("Invalid value: %d\n", arr[i]);
            return;
        }
        buckets[j]++;
    }
    
    for (i = 1; i < 100; i++) {
        if (buckets[i] > 0) {
            printf("Bucket %d: %d\n", i, buckets[i]);
            k = buckets[i];
            buckets[i] = 0;
            for (j = 0; j < k; j++) {
                arr[j] = i * (max_val - min_val) + min_val;
            }
        }
    }
    
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = {2, 5, 3, 9, 4, 1, 6, 8, 7, 0};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    bucketSort(arr, n);
    
    return 0;
}