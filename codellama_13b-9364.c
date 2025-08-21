//Code Llama-13B DATASET v1.0 Category: Sorting ; Style: enthusiastic
/*
* Unique C Sorting Example Program in an Enthusiastic Style
*
* This program takes a list of numbers as input and sorts them in ascending order.
* It uses a combination of insertion sort and selection sort to achieve this.
*
* The program is written in a enthusiastic style, with comments and variable names that
* convey the enthusiasm of the programmer.
*/

#include <stdio.h>
#include <stdlib.h>

/* Define the list of numbers to be sorted */
int nums[] = {3, 2, 1, 4, 5, 6, 7, 8, 9, 10};

/* Define the size of the list */
int size = sizeof(nums) / sizeof(int);

/* Define the insertion sort function */
void insertion_sort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int j = i - 1;
        int temp = arr[i];
        while (j >= 0 && arr[j] > temp) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = temp;
    }
}

/* Define the selection sort function */
void selection_sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

int main() {
    /* Print the original list of numbers */
    printf("Original list: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    /* Sort the list using insertion sort */
    insertion_sort(nums, size);

    /* Print the sorted list using insertion sort */
    printf("Sorted list using insertion sort: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    /* Sort the list using selection sort */
    selection_sort(nums, size);

    /* Print the sorted list using selection sort */
    printf("Sorted list using selection sort: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", nums[i]);
    }
    printf("\n");

    return 0;
}