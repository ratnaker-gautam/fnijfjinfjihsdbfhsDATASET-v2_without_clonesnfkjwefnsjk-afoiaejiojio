//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

int main() {
    // Create an array of integers
    int array[100];
    
    // Generate random numbers and store them in the array
    for (int i = 0; i < 100; i++) {
        array[i] = rand() % 10;
    }
    
    // Sort the array using quicksort
    int left = 0;
    int right = 99;
    int pivot = array[right];
    while (left < right) {
        while (array[left] < pivot) {
            left++;
        }
        while (array[right] > pivot) {
            right--;
        }
        if (left < right) {
            int temp = array[left];
            array[left] = array[right];
            array[right] = temp;
            left++;
            right--;
        }
    }
    
    // Print the sorted array
    for (int i = 0; i < 100; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    
    // Print the index of the largest element in the array
    int largestIndex = 0;
    for (int i = 1; i < 100; i++) {
        if (array[i] > array[largestIndex]) {
            largestIndex = i;
        }
    }
    printf("The index of the largest element is %d\n", largestIndex);
    
    return 0;
}