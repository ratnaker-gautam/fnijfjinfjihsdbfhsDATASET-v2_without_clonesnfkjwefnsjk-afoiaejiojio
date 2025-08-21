//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void bucket_sort(int arr[], int n) {
    int i, j, max, min, k, temp;
    int bucket[MAX]; //array of buckets

    //initialize all buckets to 0
    for(i=0; i<MAX; i++)
        bucket[i] = 0;

    //find the range of the array
    max = arr[0];
    min = arr[0];
    for(i=1; i<n; i++) {
        if(arr[i] > max)
            max = arr[i];
        else if(arr[i] < min)
            min = arr[i];
    }

    //calculate the size of each bucket
    k = (max - min) / n;

    //place each element in its corresponding bucket
    for(i=0; i<n; i++) {
        j = (arr[i] - min) / k; //find the index of the bucket
        bucket[j]++; //increment the count of the bucket
    }

    //place the elements back in the array
    i = 0;
    for(j=0; j<MAX; j++) {
        while(bucket[j]-- > 0) {
            arr[i++] = j*k + min; //place the element in the array
        }
    }
}

int main() {
    int arr[] = {10, 12, 15, 20, 25, 30, 40, 50, 60, 80};
    int n = sizeof(arr) / sizeof(arr[0]);

    bucket_sort(arr, n);

    printf("Sorted array:\n");
    for(int i=0; i<n; i++)
        printf("%d ", arr[i]);

    return 0;
}