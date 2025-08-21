//Falcon-180B DATASET v1.0 Category: Bucket Sort Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {

    //initialize random seed
    srand(time(NULL));

    //initialize input array
    int arr[MAX];

    //initialize bucket array
    int buckets[MAX];

    //initialize number of elements in input array
    int n = 0;

    //initialize maximum value in input array
    int max = 0;

    //initialize minimum value in input array
    int min = 1000;

    //initialize number of elements in bucket array
    int numOfBuckets = 0;

    //initialize number of elements in each bucket
    int numOfElementsInBucket[MAX] = {0};

    //initialize number of elements in input array
    int numOfElements = 0;

    //initialize input array with random values
    for (int i = 0; i < MAX; i++) {
        arr[i] = rand() % 100;
        if (arr[i] > max) {
            max = arr[i];
        }
        if (arr[i] < min) {
            min = arr[i];
        }
        n++;
    }

    //initialize number of elements in bucket array
    numOfBuckets = max - min + 1;

    //initialize number of elements in each bucket
    for (int i = 0; i < numOfBuckets; i++) {
        numOfElementsInBucket[i] = 0;
    }

    //initialize number of elements in input array
    numOfElements = n;

    //initialize input array with random values
    for (int i = 0; i < n; i++) {
        int j = arr[i] - min;
        buckets[j] = arr[i];
        numOfElementsInBucket[j]++;
    }

    //initialize input array with sorted values
    for (int i = 0; i < n; i++) {
        int j = arr[i] - min;
        arr[i] = buckets[j];
        numOfElementsInBucket[j]--;
    }

    //print input array
    printf("Input array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    //print bucket array
    printf("Bucket array: ");
    for (int i = 0; i < numOfBuckets; i++) {
        printf("%d ", buckets[i]);
    }
    printf("\n");

    //print number of elements in each bucket
    printf("Number of elements in each bucket: ");
    for (int i = 0; i < numOfBuckets; i++) {
        printf("%d ", numOfElementsInBucket[i]);
    }
    printf("\n");

    //print number of elements in input array
    printf("Number of elements in input array: %d\n", numOfElements);

    return 0;
}