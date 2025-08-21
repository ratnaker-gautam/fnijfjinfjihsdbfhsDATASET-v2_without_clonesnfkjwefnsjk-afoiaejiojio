//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

int main() {
    int arr[MAX_SIZE];
    int n, i;
    printf("Enter the number of elements you want to sort: ");
    scanf("%d", &n);

    printf("Enter the elements to be sorted: ");
    for(i=0; i<n; i++) {
        scanf("%d", &arr[i]);
    }

    bucketSort(arr, n);

    printf("Sorted array: ");
    for(i=0; i<n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

void bucketSort(int arr[], int n) {
    int i, j, max = arr[0], min = arr[0], range;
    int *temp = (int*)malloc(n*sizeof(int)); // temporary array to store the sorted elements

    // calculate the range of the array
    for(i=1; i<n; i++) {
        if(arr[i] > max) {
            max = arr[i];
        }
        if(arr[i] < min) {
            min = arr[i];
        }
    }
    range = max - min + 1;

    // create the buckets
    int *bucket[MAX_SIZE];
    for(i=0; i<range; i++) {
        bucket[i] = (int*)malloc(n*sizeof(int)); // allocate memory for each bucket
    }

    // place the elements in the appropriate buckets
    for(i=0; i<n; i++) {
        j = (arr[i] - min)*MAX_SIZE/range; // calculate the index of the bucket
        bucket[j] = realloc(bucket[j], sizeof(int)*(1+bucket[j][0])); // reallocate memory if the bucket is full
        bucket[j][bucket[j][0]] = arr[i]; // add the element to the bucket
        bucket[j][0]++; // increase the count of elements in the bucket
    }

    // concatenate the sorted buckets to get the final sorted array
    i = 0;
    for(j=0; j<range; j++) {
        if(bucket[j]!= NULL) {
            for(int k=0; k<bucket[j][0]; k++) {
                temp[i++] = bucket[j][k];
            }
            free(bucket[j]);
        }
    }
    for(int k=0; k<n; k++) {
        arr[k] = temp[k];
    }
    free(temp);
}