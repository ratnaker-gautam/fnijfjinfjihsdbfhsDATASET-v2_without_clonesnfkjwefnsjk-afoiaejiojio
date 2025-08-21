//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 100

int custom_search(int arr[], int size, int target);

int main(int argc, char const *argv[]) {
    int arr[SIZE];
    int target;
    int i;

    srand(time(NULL));

    printf("\nIn a shocking turn of events,\n");
    printf("Your humble C programmer has decided\n");
    printf("To introduce a new C searching algorithm!\n");
    printf("\nPrepare to be amazed!\n");

    printf("\nInitializing array with random numbers...\n");
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    printf("\nEnter the target number to search for: ");
    scanf("%d", &target);

    printf("\nUsing the custom_search function to find %d in the array...\n", target);
    int result = custom_search(arr, SIZE, target);

    if (result == -1) {
        printf("\nOh noes! The target number %d was not found!\n", target);
    } else {
        printf("\nWowzers! The target number %d was found at index %d!\n", target, result);
    }

    return 0;
}

int custom_search(int arr[], int size, int target) {
    int start = 0;
    int end = size - 1;
    int mid;

    while (start <= end) {
        mid = (start + end) / 2;

        if (arr[mid] == target) {
            return mid;
        }

        if (arr[mid] < target) {
            start = mid + 1;
        } else {
            end = mid - 1;
        }
    }

    printf("\nWhat the heck?! The target number %d was not found in the array!\n", target);
    return -1;
}