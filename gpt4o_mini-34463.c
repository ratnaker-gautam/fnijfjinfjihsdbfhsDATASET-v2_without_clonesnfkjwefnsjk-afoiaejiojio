//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void populate_array(int arr[], int size);
void print_array(int arr[], int size);
int calculate_sum(int arr[], int size);
double calculate_average(int arr[], int size);
int find_max(int arr[], int size);
int find_min(int arr[], int size);
void calculate_square(int arr[], int size);
void swap(int *a, int *b);
void sort_array(int arr[], int size);
void display_menu();

int main() {
    int arr[ARRAY_SIZE];
    int choice;
    srand(time(NULL));

    populate_array(arr, ARRAY_SIZE);
    
    do {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Array Elements:\n");
                print_array(arr, ARRAY_SIZE);
                break;
            case 2:
                printf("Sum of elements: %d\n", calculate_sum(arr, ARRAY_SIZE));
                break;
            case 3:
                printf("Average of elements: %.2f\n", calculate_average(arr, ARRAY_SIZE));
                break;
            case 4:
                printf("Maximum element: %d\n", find_max(arr, ARRAY_SIZE));
                break;
            case 5:
                printf("Minimum element: %d\n", find_min(arr, ARRAY_SIZE));
                break;
            case 6:
                calculate_square(arr, ARRAY_SIZE);
                printf("Array elements squared.\n");
                break;
            case 7:
                sort_array(arr, ARRAY_SIZE);
                printf("Array sorted in ascending order.\n");
                break;
            case 8:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 8);

    return 0;
}

// Fills the array with random integers from 1-100
void populate_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100 + 1;
    }
}

// Prints the array elements to the console
void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Computes the sum of the array elements
int calculate_sum(int arr[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

// Computes the average of the array elements
double calculate_average(int arr[], int size) {
    return (double)calculate_sum(arr, size) / size;
}

// Finds the maximum element in the array
int find_max(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

// Finds the minimum element in the array
int find_min(int arr[], int size) {
    int min = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}

// Calculates the square of each element in the array
void calculate_square(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = arr[i] * arr[i];
    }
}

// Swaps two integers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Sorts the array in ascending order using Bubble Sort
void sort_array(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

// Displays the menu of options to the user
void display_menu() {
    printf("\nMenu:\n");
    printf("1. Display Array\n");
    printf("2. Calculate Sum\n");
    printf("3. Calculate Average\n");
    printf("4. Find Maximum\n");
    printf("5. Find Minimum\n");
    printf("6. Square the Elements\n");
    printf("7. Sort Array\n");
    printf("8. Exit\n");
}