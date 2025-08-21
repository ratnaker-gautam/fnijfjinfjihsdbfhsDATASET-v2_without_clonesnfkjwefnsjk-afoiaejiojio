//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUMBERS 10000
#define MAX_DIGITS 1000

int main() {
    int num_digits = 0;
    int num_numbers = 0;
    int *numbers = NULL;

    printf("Enter the number of digits per number: ");
    scanf("%d", &num_digits);

    printf("Enter the number of numbers: ");
    scanf("%d", &num_numbers);

    numbers = malloc(num_numbers * sizeof(int));

    if (numbers == NULL) {
        printf("Error: Could not allocate memory.\n");
        exit(1);
    }

    srand(time(NULL));

    for (int i = 0; i < num_numbers; i++) {
        int num = rand() % (int)pow(10, num_digits);
        numbers[i] = num;
        printf("Number %d: %d\n", i+1, num);
    }

    printf("\nSorted numbers:\n");
    merge_sort(numbers, 0, num_numbers - 1);

    for (int i = 0; i < num_numbers; i++) {
        printf("%d ", numbers[i]);
    }

    printf("\n");

    free(numbers);

    return 0;
}

void merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int L[n1], R[n2];

    for (int i = 0; i < n1; i++) {
        L[i] = arr[left + i];
    }

    for (int j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
    }

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}