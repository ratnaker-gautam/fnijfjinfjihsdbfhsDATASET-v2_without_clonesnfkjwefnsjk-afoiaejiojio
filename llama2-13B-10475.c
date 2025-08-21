//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAGIC_NUMBER 42

void swap_int(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void swap_string(char **a, char **b) {
    char *temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int arr[], int size) {
    int i, j;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap_int(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void bubble_sort_string(char *arr[], int size) {
    int i, j;
    for (i = 0; i < size - 1; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (strcmp(arr[j], arr[j + 1]) > 0) {
                swap_string(&arr[j], &arr[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int arr[10] = {3, 1, 4, 1, 5, 9, 2, 6, 8, 7};
    char *str_arr[10] = {"hello", "world", "abc", "def", "ghi", "jkl", "mno", "pqr", "stu"};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original Array: \n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Original String Array: \n");
    for (int i = 0; i < size; i++) {
        printf("%s ", str_arr[i]);
    }
    printf("\n");

    bubble_sort(arr, size);
    bubble_sort_string(str_arr, size);

    printf("Sorted Array: \n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Sorted String Array: \n");
    for (int i = 0; i < size; i++) {
        printf("%s ", str_arr[i]);
    }
    printf("\n");

    return 0;
}