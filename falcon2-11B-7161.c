//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: dynamic
#include <stdio.h>

void bucketSort(int arr[], int size) {
    int max = 0;
    
    for(int i=0; i<size; i++) {
        if(arr[i] > max) {
            max = arr[i];
        }
    }
    
    int* buckets = (int*)malloc(sizeof(int) * max);
    
    for(int i=0; i<size; i++) {
        int index = arr[i] - 1;
        buckets[index]++;
    }
    
    int min_val = 0;
    for(int i=0; i<max; i++) {
        for(int j=0; j<buckets[i]; j++) {
            int* temp = arr + (i + j);
            printf("%d ", *temp);
        }
        printf("\n");
    }
    printf("---------------------------------\n");
    
    for(int i=0; i<size; i++) {
        int index = arr[i] - 1;
        buckets[index]--;
        if(buckets[index] == 0) {
            for(int j=0; j<max; j++) {
                if(buckets[j] > 0) {
                    int* temp = arr + (j + buckets[j]);
                    int val = *temp;
                    printf("%d ", val);
                    free(temp);
                }
            }
        }
    }
}

int main() {
    int arr[] = {9, 5, 7, 4, 2, 8, 6, 1, 3};
    int size = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original Array: ");
    for(int i=0; i<size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    bucketSort(arr, size);
    
    printf("Sorted Array: ");
    for(int i=0; i<size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    return 0;
}