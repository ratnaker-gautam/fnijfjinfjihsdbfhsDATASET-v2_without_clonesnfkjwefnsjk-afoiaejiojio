//Falcon-180B DATASET v1.0 Category: Educational ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
    int arr[MAX_SIZE];
    int size;
    int i, j, temp;
    int choice;
    int sum = 0;

    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Randomly generated array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    printf("\nEnter the size of the array: ");
    scanf("%d", &size);

    for (i = 0; i < size; i++) {
        sum += arr[i];
    }

    printf("\nSum of array elements: %d\n", sum);

    printf("\nEnter your choice:\n");
    printf("1. Sort array in ascending order\n");
    printf("2. Sort array in descending order\n");
    printf("3. Exit\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            for (i = 0; i < size - 1; i++) {
                for (j = 0; j < size - i - 1; j++) {
                    if (arr[j] > arr[j + 1]) {
                        temp = arr[j];
                        arr[j] = arr[j + 1];
                        arr[j + 1] = temp;
                    }
                }
            }
            printf("\nSorted array in ascending order:\n");
            for (i = 0; i < size; i++) {
                printf("%d ", arr[i]);
            }
            break;
        case 2:
            for (i = 0; i < size - 1; i++) {
                for (j = 0; j < size - i - 1; j++) {
                    if (arr[j] < arr[j + 1]) {
                        temp = arr[j];
                        arr[j] = arr[j + 1];
                        arr[j + 1] = temp;
                    }
                }
            }
            printf("\nSorted array in descending order:\n");
            for (i = 0; i < size; i++) {
                printf("%d ", arr[i]);
            }
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice!\n");
            break;
    }

    return 0;
}