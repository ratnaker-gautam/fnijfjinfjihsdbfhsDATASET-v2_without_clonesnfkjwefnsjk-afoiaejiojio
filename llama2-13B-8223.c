//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SORT_MAX 100

// Function to sort an array of integers using bubble sort
void sortInt(int arr[], int n) {
    int i, j, temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Function to sort an array of strings using bubble sort
void sortStr(char arr[], int n) {
    int i, j, temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (strcmp(arr[j], arr[j + 1]) > 0) {
                temp = strcpy(arr[j], arr[j + 1]);
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int arrInt[SORT_MAX] = {3, 2, 6, 1, 4};
    char arrStr[SORT_MAX][20] = {"Hello", "World", "C++", "is", "cool"};

    // Sort the integer array using bubble sort
    sortInt(arrInt, sizeof(arrInt) / sizeof(arrInt[0]));

    // Sort the string array using bubble sort
    sortStr(arrStr, sizeof(arrStr) / sizeof(arrStr[0]));

    // Print the sorted arrays
    for (int i = 0; i < sizeof(arrInt) / sizeof(arrInt[0]); i++) {
        printf("%d ", arrInt[i]);
    }
    printf("\n");

    for (int i = 0; i < sizeof(arrStr) / sizeof(arrStr[0]); i++) {
        printf("%s ", arrStr[i]);
    }
    printf("\n");

    return 0;
}