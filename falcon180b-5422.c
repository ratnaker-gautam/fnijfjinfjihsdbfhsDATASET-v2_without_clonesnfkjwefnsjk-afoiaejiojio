//Falcon-180B DATASET v1.0 Category: Educational ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
    int arr[MAX_SIZE];
    int size;
    int choice;
    int i;

    srand(time(NULL));
    size = rand() % MAX_SIZE + 1;

    // Fill the array with random integers
    for (i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    // Ask the user to choose an operation
    printf("Choose an operation:\n");
    printf("1. Sort the array in ascending order\n");
    printf("2. Sort the array in descending order\n");
    printf("3. Find the sum of all elements in the array\n");
    printf("4. Find the average of all elements in the array\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            for (i = 0; i < size - 1; i++) {
                for (int j = 0; j < size - i - 1; j++) {
                    if (arr[j] > arr[j + 1]) {
                        int temp = arr[j];
                        arr[j] = arr[j + 1];
                        arr[j + 1] = temp;
                    }
                }
            }
            printf("Sorted array in ascending order:\n");
            for (i = 0; i < size; i++) {
                printf("%d ", arr[i]);
            }
            break;
        case 2:
            for (i = 0; i < size - 1; i++) {
                for (int j = 0; j < size - i - 1; j++) {
                    if (arr[j] < arr[j + 1]) {
                        int temp = arr[j];
                        arr[j] = arr[j + 1];
                        arr[j + 1] = temp;
                    }
                }
            }
            printf("Sorted array in descending order:\n");
            for (i = 0; i < size; i++) {
                printf("%d ", arr[i]);
            }
            break;
        case 3:
            int sum = 0;
            for (i = 0; i < size; i++) {
                sum += arr[i];
            }
            printf("Sum of all elements in the array: %d\n", sum);
            break;
        case 4:
            float avg;
            if (size == 0) {
                avg = 0;
            } else {
                int sum = 0;
                for (i = 0; i < size; i++) {
                    sum += arr[i];
                }
                avg = (float) sum / size;
            }
            printf("Average of all elements in the array: %.2f\n", avg);
            break;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}