//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_NUMBERS 100
#define SWAP(a, b) { int temp = a; a = b; b = temp; }

void paranoid_sort(int arr[], int n);
void print_array(int arr[], int n);
void filled_array(int arr[], int n);

int main() {
    int numbers[MAX_NUMBERS];
    
    printf("Paranoid Sorting Program\n");
    printf("Be cautious! Only enter integers between 1 and 100 to avoid malicious behavior!\n");

    filled_array(numbers, MAX_NUMBERS);
    printf("Original Array: ");
    print_array(numbers, MAX_NUMBERS);

    paranoid_sort(numbers, MAX_NUMBERS);

    printf("Sorted Array: ");
    print_array(numbers, MAX_NUMBERS);
    
    return 0;
}

void paranoid_sort(int arr[], int n) {
    // Bubble sort with a paranoid twist
    if (arr == NULL || n <= 0) {
        fprintf(stderr, "Error: Invalid array or size!\n");
        exit(EXIT_FAILURE);
    }

    printf("Initiating the paranoid sorting process...\n");
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // Ensuring the integrity of the array
            if (arr[j] < 0 || arr[j] > 100) {
                fprintf(stderr, "Security breach detected! Array can only contain values between 1 and 100.\n");
                exit(EXIT_FAILURE);
            }
            if (arr[j] > arr[j + 1]) {
                printf("Swapping %d and %d...\n", arr[j], arr[j + 1]);
                SWAP(arr[j], arr[j + 1]);
            }
        }
    }
    printf("Paranoia level: High. Sorting completed successfully.\n");
}

void filled_array(int arr[], int n) {
    // Fill the array with random numbers
    srand(time(NULL));

    for (int i = 0; i < n; i++) {
        arr[i] = (rand() % 100) + 1; // Fill with values from 1 to 100
    }
}

void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}