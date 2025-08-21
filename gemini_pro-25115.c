//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of elements in the array
#define MAX_SIZE 100

// Define the range of random numbers
#define MIN_NUM 0
#define MAX_NUM 100

// Function to generate a random number between min and max
int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to swap two elements in an array
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Function to print an array
void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Function to sort an array using the bubble sort algorithm
void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                swap(&array[j], &array[j + 1]);
            }
        }
    }
}

// Function to find the sum of all elements in an array
int sum_array(int *array, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

// Function to find the average of all elements in an array
float average_array(int *array, int size) {
    int sum = sum_array(array, size);
    float average = (float)sum / size;
    return average;
}

// Function to find the maximum element in an array
int max_array(int *array, int size) {
    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

// Function to find the minimum element in an array
int min_array(int *array, int size) {
    int min = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] < min) {
            min = array[i];
        }
    }
    return min;
}

// Function to find the range of an array (maximum - minimum)
int range_array(int *array, int size) {
    int min = min_array(array, size);
    int max = max_array(array, size);
    return max - min;
}

// Function to find the median of an array (middle value)
float median_array(int *array, int size) {
    // Sort the array
    bubble_sort(array, size);

    // If the size is even, return the average of the two middle values
    if (size % 2 == 0) {
        return (float)(array[size / 2] + array[size / 2 - 1]) / 2;
    }
    // If the size is odd, return the middle value
    else {
        return (float)array[size / 2];
    }
}

// Function to find the mode of an array (most frequent value)
int mode_array(int *array, int size) {
    // Create an array to store the frequency of each element
    int frequency[MAX_NUM - MIN_NUM + 1] = {0};

    // Count the frequency of each element
    for (int i = 0; i < size; i++) {
        frequency[array[i] - MIN_NUM]++;
    }

    // Find the maximum frequency
    int max_frequency = 0;
    int mode = MIN_NUM;
    for (int i = 0; i < MAX_NUM - MIN_NUM + 1; i++) {
        if (frequency[i] > max_frequency) {
            max_frequency = frequency[i];
            mode = i + MIN_NUM;
        }
    }

    return mode;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of random numbers
    int array[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        array[i] = generate_random_number(MIN_NUM, MAX_NUM);
    }

    // Print the original array
    printf("Original array:\n");
    print_array(array, MAX_SIZE);

    // Sort the array
    bubble_sort(array, MAX_SIZE);

    // Print the sorted array
    printf("Sorted array:\n");
    print_array(array, MAX_SIZE);

    // Print the sum of the array
    int sum = sum_array(array, MAX_SIZE);
    printf("Sum of the array: %d\n", sum);

    // Print the average of the array
    float average = average_array(array, MAX_SIZE);
    printf("Average of the array: %.2f\n", average);

    // Print the maximum element of the array
    int max = max_array(array, MAX_SIZE);
    printf("Maximum element of the array: %d\n", max);

    // Print the minimum element of the array
    int min = min_array(array, MAX_SIZE);
    printf("Minimum element of the array: %d\n", min);

    // Print the range of the array
    int range = range_array(array, MAX_SIZE);
    printf("Range of the array: %d\n", range);

    // Print the median of the array
    float median = median_array(array, MAX_SIZE);
    printf("Median of the array: %.2f\n", median);

    // Print the mode of the array
    int mode = mode_array(array, MAX_SIZE);
    printf("Mode of the array: %d\n", mode);

    return 0;
}