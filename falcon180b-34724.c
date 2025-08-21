//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

int arr[MAX_SIZE];
int n;

void binary_search(int target) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid] == target) {
            printf("Element found at position %d\n", mid);
            return;
        }

        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    printf("Element not found\n");
}

void linear_search(int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            printf("Element found at position %d\n", i);
            return;
        }
    }

    printf("Element not found\n");
}

void main() {
    printf("Enter the number of elements: ");
    scanf("%d", &n);

    printf("Enter the elements:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Choose the search algorithm:\n");
    printf("1. Binary search\n");
    printf("2. Linear search\n");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            int target;
            printf("Enter the target element: ");
            scanf("%d", &target);
            binary_search(target);
            break;
        case 2:
            target = 0;
            printf("Enter the target element: ");
            scanf("%d", &target);
            linear_search(target);
            break;
        default:
            printf("Invalid choice\n");
    }
}