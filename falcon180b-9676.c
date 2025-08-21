//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define MAX_VAL 100

int arr[MAX_SIZE];
int search_val;

void generate_array() {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % MAX_VAL;
    }
}

void print_array() {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int binary_search(int* arr, int size, int val) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] == val) {
            return mid;
        } else if (arr[mid] < val) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

int linear_search(int* arr, int size, int val) {
    int i;

    for (i = 0; i < size; i++) {
        if (arr[i] == val) {
            return i;
        }
    }

    return -1;
}

int main() {
    srand(time(NULL));
    generate_array();
    print_array();

    int choice;
    printf("Enter 1 for binary search or 2 for linear search: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter search value: ");
        scanf("%d", &search_val);
        int result = binary_search(arr, MAX_SIZE, search_val);
        if (result == -1) {
            printf("Element not found!\n");
        } else {
            printf("Element found at index %d\n", result);
        }
    } else if (choice == 2) {
        printf("Enter search value: ");
        scanf("%d", &search_val);
        int result = linear_search(arr, MAX_SIZE, search_val);
        if (result == -1) {
            printf("Element not found!\n");
        } else {
            printf("Element found at index %d\n", result);
        }
    } else {
        printf("Invalid choice!\n");
    }

    return 0;
}