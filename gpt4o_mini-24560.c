//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 50

void generate_random_numbers(int *arr, int size);
void print_array(int *arr, int size);
int calculate_sum(int *arr, int size);
float calculate_average(int *arr, int size);
int find_maximum(int *arr, int size);
int find_minimum(int *arr, int size);
void sort_array(int *arr, int size);
void print_sorted_array(int *arr, int size);
void swap(int *a, int *b);

int main() {
    int numbers[MAX_NUMBERS];
    int num_count = 0;

    // Seed the random number generator
    srand(time(0));

    // Generate random numbers
    printf("Generating random numbers...\n");
    generate_random_numbers(numbers, MAX_NUMBERS);
    num_count = MAX_NUMBERS;

    // Print the array
    printf("Generated Random Numbers:\n");
    print_array(numbers, num_count);

    // Calculate and display the sum
    int sum = calculate_sum(numbers, num_count);
    printf("Sum of numbers: %d\n", sum);

    // Calculate and display the average
    float average = calculate_average(numbers, num_count);
    printf("Average of numbers: %.2f\n", average);

    // Find and display the maximum value
    int max_value = find_maximum(numbers, num_count);
    printf("Maximum value: %d\n", max_value);

    // Find and display the minimum value
    int min_value = find_minimum(numbers, num_count);
    printf("Minimum value: %d\n", min_value);

    // Sort the array and display
    sort_array(numbers, num_count);
    printf("Sorted Random Numbers:\n");
    print_sorted_array(numbers, num_count);

    return 0;
}

void generate_random_numbers(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers between 0 and 99
    }
}

void print_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int calculate_sum(int *arr, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

float calculate_average(int *arr, int size) {
    int sum = calculate_sum(arr, size);
    return (float)sum / size;
}

int find_maximum(int *arr, int size) {
    int max_value = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max_value) {
            max_value = arr[i];
        }
    }
    return max_value;
}

int find_minimum(int *arr, int size) {
    int min_value = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < min_value) {
            min_value = arr[i];
        }
    }
    return min_value;
}

void sort_array(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void print_sorted_array(int *arr, int size) {
    print_array(arr, size);
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}