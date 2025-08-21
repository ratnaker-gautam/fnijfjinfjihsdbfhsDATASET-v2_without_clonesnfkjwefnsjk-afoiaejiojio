//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: funny
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1000000 // Maximum number to check for primes
#define TRUE 1 // Define TRUE and FALSE
#define FALSE 0

// Function to check if a number is prime
int is_prime(int n) {
    int i;
    for(i=2;i<=sqrt(n);i++) {
        if(n%i==0) {
            return FALSE;
        }
    }
    return TRUE;
}

int main() {
    int i,j,count=0; // Initialize variables
    srand(time(NULL)); // Initialize random seed
    int *numbers = (int *)malloc(MAX*sizeof(int)); // Allocate memory for numbers array
    if(numbers == NULL) {
        printf("Memory error\n");
        exit(1);
    }

    // Fill the array with random numbers
    for(i=0;i<MAX;i++) {
        numbers[i] = rand() % MAX;
    }

    // Print the array before sorting
    printf("Unsorted array:\n");
    for(i=0;i<MAX;i++) {
        printf("%d ",numbers[i]);
    }
    printf("\n");

    // Sort the array
    for(i=0;i<MAX-1;i++) {
        for(j=i+1;j<MAX;j++) {
            if(numbers[i] > numbers[j]) {
                int temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
            }
        }
    }

    // Print the sorted array
    printf("Sorted array:\n");
    for(i=0;i<MAX;i++) {
        printf("%d ",numbers[i]);
    }
    printf("\n");

    // Count the number of prime numbers in the array
    for(i=0;i<MAX;i++) {
        if(is_prime(numbers[i])) {
            count++;
        }
    }

    // Print the total count of prime numbers
    printf("Total count of prime numbers: %d\n",count);

    // Free the memory allocated for the array
    free(numbers);

    return 0;
}