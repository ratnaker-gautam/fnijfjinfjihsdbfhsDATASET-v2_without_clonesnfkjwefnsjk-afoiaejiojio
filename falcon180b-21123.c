//Falcon-180B DATASET v1.0 Category: Sorting ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define MAX_VALUE 1000

int main() {
    int arr[SIZE];
    int i, n, temp;
    char sort_type;

    // generate random array
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % MAX_VALUE;
    }

    // ask user for sorting type
    printf("Enter sorting type (b for bubble sort, s for selection sort, i for insertion sort): ");
    scanf("%c", &sort_type);

    // perform selected sorting algorithm
    switch (sort_type) {
        case 'b':
            for (i = 0; i < SIZE - 1; i++) {
                for (n = 0; n < SIZE - i - 1; n++) {
                    if (arr[n] > arr[n + 1]) {
                        temp = arr[n];
                        arr[n] = arr[n + 1];
                        arr[n + 1] = temp;
                    }
                }
            }
            break;
        case's':
            for (i = 0; i < SIZE - 1; i++) {
                int min_idx = i;
                for (n = i + 1; n < SIZE; n++) {
                    if (arr[n] < arr[min_idx]) {
                        min_idx = n;
                    }
                }
                temp = arr[i];
                arr[i] = arr[min_idx];
                arr[min_idx] = temp;
            }
            break;
        case 'i':
            for (i = 1; i < SIZE; i++) {
                int j = i - 1;
                while (j >= 0 && arr[j] > arr[i]) {
                    arr[j + 1] = arr[j];
                    j--;
                }
                arr[j + 1] = arr[i];
            }
            break;
        default:
            printf("Invalid sorting type.\n");
            return 0;
    }

    // print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}