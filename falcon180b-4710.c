//Falcon-180B DATASET v1.0 Category: Educational ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
    int arr[MAX_SIZE];
    int size, i, j, temp;
    char choice;
    srand(time(NULL));

    // Initialize array with random integers
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using bubble sort
    for (i = 0; i < MAX_SIZE - 1; i++) {
        for (j = 0; j < MAX_SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    printf("Sorted array: ");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Ask user if they want to generate a new array
    do {
        printf("\nDo you want to generate a new array? (y/n): ");
        scanf("%c", &choice);
        if (choice!= 'y' && choice!= 'n') {
            printf("Invalid choice. Please enter 'y' or 'n'.\n");
        }
    } while (choice!= 'y' && choice!= 'n');

    if (choice == 'y') {
        // Ask user for new array size
        printf("\nEnter new array size (up to %d): ", MAX_SIZE);
        scanf("%d", &size);

        // Initialize new array with random integers
        for (i = 0; i < size; i++) {
            arr[i] = rand() % 100;
        }

        // Sort the new array using bubble sort
        for (i = 0; i < size - 1; i++) {
            for (j = 0; j < size - i - 1; j++) {
                if (arr[j] > arr[j + 1]) {
                    temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }

        printf("\nNew sorted array: ");
        for (i = 0; i < size; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
    } else {
        printf("\nExiting program...\n");
    }

    return 0;
}