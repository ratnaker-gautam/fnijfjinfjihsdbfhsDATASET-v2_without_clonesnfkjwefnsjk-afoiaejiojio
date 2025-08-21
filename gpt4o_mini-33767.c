//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 20

void generate_numbers(int *arr, int size);
void display_numbers(const int *arr, int size);
int calculate_sum(const int *arr, int size);
float calculate_average(const int *arr, int size);
int find_maximum(const int *arr, int size);
int find_minimum(const int *arr, int size);
void sort_numbers(int *arr, int size);
void swap(int *a, int *b);

int main() {
    srand(time(NULL)); // Seed the random number generator

    int numbers[MAX_NUMBERS];
    
    // Generating random numbers
    generate_numbers(numbers, MAX_NUMBERS);
    printf("Generated Numbers:\n");
    display_numbers(numbers, MAX_NUMBERS);

    // Calculating and displaying sum
    int sum = calculate_sum(numbers, MAX_NUMBERS);
    printf("Sum: %d\n", sum);

    // Calculating and displaying average
    float average = calculate_average(numbers, MAX_NUMBERS);
    printf("Average: %.2f\n", average);

    // Finding and displaying maximum and minimum
    int max = find_maximum(numbers, MAX_NUMBERS);
    int min = find_minimum(numbers, MAX_NUMBERS);
    printf("Maximum: %d\n", max);
    printf("Minimum: %d\n", min);

    // Sorting and displaying the sorted numbers
    sort_numbers(numbers, MAX_NUMBERS);
    printf("Sorted Numbers:\n");
    display_numbers(numbers, MAX_NUMBERS);

    return 0;
}

void generate_numbers(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Random numbers from 0 to 99
    }
}

void display_numbers(const int *arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int calculate_sum(const int *arr, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum;
}

float calculate_average(const int *arr, int size) {
    int sum = calculate_sum(arr, size);
    return (float)sum / size; // Calculate average
}

int find_maximum(const int *arr, int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int find_minimum(const int *arr, int size) {
    int min = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }
    return min;
}

void sort_numbers(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]); // Swap if the current element is greater than the next
            }
        }
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}