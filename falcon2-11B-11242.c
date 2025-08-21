//Falcon2-11B DATASET v1.0 Category: Bucket Sort Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

int main() {
    int numElements, i;
    int *inputArray, *buckets[1000]; // Create an array of buckets

    // Initialize the input array
    scanf("%d", &numElements);
    inputArray = (int*)malloc(numElements * sizeof(int));
    for (i = 0; i < numElements; i++) {
        scanf("%d", &inputArray[i]);
    }

    // Initialize the bucket array with NULL values
    for (i = 0; i < 1000; i++) {
        buckets[i] = NULL;
    }

    // Function to add elements to the buckets
    void add_element(int element, int *buckets[], int bucketIndex) {
        if (buckets[bucketIndex] == NULL) {
            buckets[bucketIndex] = (int*)malloc(sizeof(int));
            (*buckets)[bucketIndex] = element;
        } else {
            (*buckets)[bucketIndex] += element;
        }
    }

    // Function to print the buckets
    void print_buckets(int *buckets[], int numBuckets) {
        for (int i = 0; i < numBuckets; i++) {
            if (buckets[i]!= NULL) {
                printf("[%d] ", i);
                printf("%d\n", (*buckets)[i]);
            } else {
                printf("[%d] ", i);
                printf("NULL\n");
            }
        }
    }

    // Implement the bucket sort algorithm
    for (i = 0; i < numElements; i++) {
        int bucketIndex = i % 1000;
        add_element(inputArray[i], buckets, bucketIndex);
    }

    // Print the buckets
    print_buckets(buckets, 1000);

    return 0;
}