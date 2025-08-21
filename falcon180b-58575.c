//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: excited
#include<stdio.h>
#include<stdlib.h>

#define MAX 100

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void bucketSort(int arr[], int n) {
    int i, j, count[MAX] = {0};
    int bucket[MAX];

    for(i=0; i<n; i++) {
        count[(arr[i])/10]++;
    }

    for(i=0; i<MAX; i++) {
        for(j=0; j<count[i]; j++) {
            bucket[j] = i*10+9;
            count[i]--;
        }
        for(j=0; j<n; j++) {
            if((arr[j])/10 == i) {
                arr[j] = bucket[count[i]++];
            }
        }
    }
}

void printArray(int arr[], int size) {
    int i;
    for(i=0; i<size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = {23, 45, 67, 12, 56, 89};
    int n = sizeof(arr)/sizeof(arr[0]);

    printf("Unsorted array: ");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted array: ");
    printArray(arr, n);

    return 0;
}