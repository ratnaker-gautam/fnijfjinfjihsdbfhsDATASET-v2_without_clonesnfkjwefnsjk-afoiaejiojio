//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define SECRET_NUMBER 7

void generate_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Fill array with random numbers
    }
}

void print_array(int arr[], int size) {
    printf("Behold, the array of numbers:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int linear_search(int arr[], int size, int key) {
    printf("In the realm of the linear search, let the quest begin!\n");
    for (int i = 0; i < size; i++) {
        if (arr[i] == key) {
            printf("Huzzah! The treasure %d found at index %d!\n", key, i);
            return i; // Key found
        }
    }
    printf("Alas! The treasure %d is lost in the abyss!\n", key);
    return -1; // Key not found
}

void quicksort(int arr[], int left, int right) {
    int i = left, j = right, tmp;
    int pivot = arr[(left + right) / 2]; // Pivot selection

    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            // Swap
            tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    };

    if (left < j) quicksort(arr, left, j);
    if (i < right) quicksort(arr, i, right);
}

int binary_search(int arr[], int size, int key) {
    int left = 0, right = size - 1;
    printf("As we delve into the binary search, follow the clues carefully...\n");
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (arr[mid] == key) {
            printf("Eureka! The treasure %d found at index %d!\n", key, mid);
            return mid; // Key found
        } else if (arr[mid] < key) {
            left = mid + 1; // Move right
        } else {
            right = mid - 1; // Move left
        }
    }
    printf("The treasure %d remains elusive!\n", key);
    return -1; // Key not found
}

int main() {
    srand(time(NULL)); // For random number generation
    int arr[MAX_SIZE];
    generate_array(arr, MAX_SIZE);
    
    // Puzzling output to indicate the sorting
    printf("First, we must order our array to find the secret...\n");
    print_array(arr, MAX_SIZE);
    
    // Sort the array using quicksort
    quicksort(arr, 0, MAX_SIZE - 1);
    printf("The array is now in order, like the stars in the night sky:\n");
    print_array(arr, MAX_SIZE);
    
    // The user is invited to choose a treasure to find
    int key;
    printf("Choose your treasure, brave adventurer (0-99): ");
    scanf("%d", &key);
    
    // Perform the searches
    printf("\nStarting the linear search...\n");
    linear_search(arr, MAX_SIZE, key);
    
    printf("\nNow, it’s time for the binary search...\n");
    binary_search(arr, MAX_SIZE, key);

    return 0;
}