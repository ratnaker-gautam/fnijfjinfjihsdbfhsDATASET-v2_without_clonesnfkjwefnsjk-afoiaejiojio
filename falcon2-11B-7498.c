//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define MAX_SIZE 1000
#define BUCKET_SIZE 100
int main() {
    int n, i, j, k, bucket_size;
    int arr[MAX_SIZE];
    int *bucket[BUCKET_SIZE];
    int count[MAX_SIZE];
    int sum = 0;
    srand(time(NULL));
    
    // Initialize array with random integers
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 1000;
    }
    
    // Calculate the number of buckets required
    bucket_size = ceil(MAX_SIZE / BUCKET_SIZE);
    
    // Initialize all buckets to NULL
    for (i = 0; i < BUCKET_SIZE; i++) {
        bucket[i] = NULL;
    }
    
    // Insert elements into buckets
    for (i = 0; i < MAX_SIZE; i++) {
        k = arr[i] % BUCKET_SIZE;
        if (bucket[k] == NULL) {
            bucket[k] = (int *)malloc(sizeof(int));
        }
        bucket[k][count[k]] = arr[i];
        count[k]++;
    }
    
    // Merge elements from buckets into the final array
    for (i = 0; i < BUCKET_SIZE; i++) {
        if (bucket[i]!= NULL) {
            for (j = 0; j < count[i]; j++) {
                for (k = 0; k < MAX_SIZE - i; k++) {
                    sum += bucket[i][j];
                    arr[k + j] = sum % 1000;
                    sum /= 1000;
                }
            }
        }
    }
    
    // Print the sorted array
    printf("Sorted array: \n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    // Free allocated memory
    for (i = 0; i < BUCKET_SIZE; i++) {
        if (bucket[i]!= NULL) {
            free(bucket[i]);
        }
    }
    
    return 0;
}