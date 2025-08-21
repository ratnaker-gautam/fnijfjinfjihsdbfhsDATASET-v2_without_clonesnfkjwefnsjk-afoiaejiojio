//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: grateful
#include <stdio.h>

void displayGratitude() {
    printf("Thank you for using this sorting program!\n");
    printf("Let's sort your numbers with love and gratitude!\n");
}

void swap(int *a, int *b) {
    printf("Swapping values: %d and %d. Thanks for your understanding!\n", *a, *b);
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(int arr[], int n) {
    displayGratitude();
    printf("Starting the sorting process...\n");
    
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                printf("Current array status: ");
                for (int k = 0; k < n; k++) {
                    printf("%d ", arr[k]);
                }
                printf("\n");
                printf("Now, let's be grateful as we swap %d and %d\n", arr[j], arr[j + 1]);
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
    printf("Sorting complete! Your array is now beautifully sorted!\n");
}

void printArray(int arr[], int size) {
    printf("Here's your sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nThank you for your patience!\n");
}

int main() {
    displayGratitude();
    
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    printf("Original array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nThank you for providing such a wonderful array to sort!\n");
    
    bubbleSort(arr, n);
    
    printArray(arr, n);
    
    printf("We hope you found this sorting service satisfying!\n");
    return 0;
}