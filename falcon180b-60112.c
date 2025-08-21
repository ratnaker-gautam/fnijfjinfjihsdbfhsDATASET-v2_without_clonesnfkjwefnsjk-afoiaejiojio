//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000

int main() {
    int arr[SIZE];
    srand(time(NULL));

    // Fill the array with random integers
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Calculate the sum and average of the array
    int sum = 0;
    int count = 0;
    for (int i = 0; i < SIZE; i++) {
        sum += arr[i];
        count++;
    }
    double avg = (double) sum / count;

    // Count the number of even and odd numbers in the array
    int even_count = 0;
    int odd_count = 0;
    for (int i = 0; i < SIZE; i++) {
        if (arr[i] % 2 == 0) {
            even_count++;
        } else {
            odd_count++;
        }
    }

    // Sort the array in ascending order
    for (int i = 0; i < SIZE - 1; i++) {
        for (int j = i + 1; j < SIZE; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // Print the results
    printf("The sum of the array is %d\n", sum);
    printf("The average of the array is %.2f\n", avg);
    printf("There are %d even numbers and %d odd numbers in the array\n", even_count, odd_count);
    printf("The sorted array is:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}