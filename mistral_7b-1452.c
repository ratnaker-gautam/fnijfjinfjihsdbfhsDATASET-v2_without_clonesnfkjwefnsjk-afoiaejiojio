//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

// Function to print the array
void print_array(char arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%c ", arr[i]);
    }
    printf("\n");
}

// Function to search for a character in an array
int c_search(char arr[], char target, int size) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

// Function to generate a random array
void generate_random_array(char arr[]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 26 + 'a';
    }
}

// Function to swap two elements in an array
void swap(char arr[], int i, int j) {
    char temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Function to sort an array using bubble sort
void bubble_sort(char arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr, j, j + 1);
            }
        }
    }
}

// Function to search for a character in a sorted array using binary search
int binary_search(char arr[], char target, int size) {
    int low = 0;
    int high = size - 1;

    while (low <= high) {
        int mid = (low + high) / 2;

        if (arr[mid] == target) {
            return mid;
        }

        if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

int main() {
    char arr[MAX_SIZE];
    char target;
    int size, index;

    // Initialize random array
    srand(time(NULL));
    generate_random_array(arr);
    print_array(arr, MAX_SIZE);

    // Search for a character in the random array
    printf("Enter the character to search for: ");
    scanf(" %c", &target);
    index = c_search(arr, target, MAX_SIZE);
    if (index == -1) {
        printf("Character not found!\n");
    } else {
        printf("Character found at index %d!\n", index);
    }

    // Sort the array using bubble sort
    bubble_sort(arr, MAX_SIZE);
    print_array(arr, MAX_SIZE);

    // Search for a character in the sorted array using binary search
    printf("Enter the character to search for (in sorted array): ");
    scanf(" %c", &target);
    index = binary_search(arr, target, MAX_SIZE);
    if (index == -1) {
        printf("Character not found!\n");
    } else {
        printf("Character found at index %d!\n", index);
    }

    return 0;
}