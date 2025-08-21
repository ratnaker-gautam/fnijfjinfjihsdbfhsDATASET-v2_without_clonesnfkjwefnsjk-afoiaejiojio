//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int main() {
    int arr[MAX_SIZE];
    int n, search_val;
    char choice;
    srand(time(NULL));

    do {
        printf("Enter the size of the array (max %d): ", MAX_SIZE);
        scanf("%d", &n);
    } while (n <= 0 || n > MAX_SIZE);

    printf("Enter the elements of the array:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Enter the value you want to search: ");
    scanf("%d", &search_val);

    printf("Enter the search algorithm you want to use:\n1. Linear Search\n2. Binary Search\n");
    scanf(" %c", &choice);

    switch (choice) {
        case '1':
            linear_search(arr, n, search_val);
            break;
        case '2':
            binary_search(arr, n, search_val);
            break;
        default:
            printf("Invalid choice!\n");
    }

    return 0;
}

void linear_search(int arr[], int n, int search_val) {
    int index = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] == search_val) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Value not found in the array!\n");
    } else {
        printf("Value found at index %d!\n", index);
    }
}

void binary_search(int arr[], int n, int search_val) {
    int left = 0, right = n - 1;
    int mid;

    while (left <= right) {
        mid = (left + right) / 2;

        if (arr[mid] == search_val) {
            printf("Value found at index %d!\n", mid);
            return;
        } else if (arr[mid] < search_val) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    printf("Value not found in the array!\n");
}