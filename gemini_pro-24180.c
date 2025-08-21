//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STR_LEN 100

void swap(char **a, char **b) {
    char *temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] < b[i]) {
            return -1;
        } else if (a[i] > b[i]) {
            return 1;
        }
        i++;
    }
    if (a[i] == '\0' && b[i] != '\0') {
        return -1;
    } else if (a[i] != '\0' && b[i] == '\0') {
        return 1;
    }
    return 0;
}

void bubble_sort(char **array, int size) {
    int i, j;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (compare(array[j], array[j + 1]) > 0) {
                swap(&array[j], &array[j + 1]);
            }
        }
    }
}

void print_array(char **array, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s ", array[i]);
    }
    printf("\n");
}

int main() {
    char *array[] = {"apple", "banana", "cherry", "dog", "elephant", "fish", "grape", "horse", "ice cream", "juice"};
    int size = sizeof(array) / sizeof(array[0]);

    printf("Unsorted array:\n");
    print_array(array, size);

    bubble_sort(array, size);

    printf("Sorted array:\n");
    print_array(array, size);

    return 0;
}