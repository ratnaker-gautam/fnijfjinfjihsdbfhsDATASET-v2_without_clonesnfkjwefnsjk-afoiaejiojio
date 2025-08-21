//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char *name;
    int age;
} Person;

void shift(int arr[], int n, int k) {
    for (int i = 0; i < n; i++) {
        int temp = arr[i];
        if (temp!= k) {
            arr[i] = arr[i + 1];
        } else {
            arr[i] = arr[i - 1];
        }
    }
}

int binarySearch(Person arr[], int n, int target) {
    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid].age == target) {
            return mid;
        } else if (arr[mid].age < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

int main() {
    Person arr[] = {{"Alice", 25}, {"Bob", 30}, {"Charlie", 20}, {"Dave", 35}};
    int n = sizeof(arr) / sizeof(arr[0]);

    int target = 30;
    int index = binarySearch(arr, n, target);

    if (index!= -1) {
        printf("Found %s at index %d\n", arr[index].name, index);
    } else {
        printf("Element not found\n");
    }

    return 0;
}