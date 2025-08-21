//GEMINI-pro DATASET v1.0 Category: Educational ; Style: calm
#include <stdio.h>

#define MAX_SIZE 100

// Function to print a greeting
void print_greeting() {
    printf("Hello, world!\n");
}

// Function to print a farewell
void print_farewell() {
    printf("Goodbye, world!\n");
}

// Function to print a message
void print_message(char *message) {
    printf("%s\n", message);
}

// Function to print an array
void print_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

// Function to find the sum of an array
int sum_array(int *array, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }
    return sum;
}

// Function to find the average of an array
double average_array(int *array, int size) {
    double average = (double) sum_array(array, size) / size;
    return average;
}

// Function to find the maximum value in an array
int max_array(int *array, int size) {
    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] > max) {
            max = array[i];
        }
    }
    return max;
}

// Function to find the minimum value in an array
int min_array(int *array, int size) {
    int min = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] < min) {
            min = array[i];
        }
    }
    return min;
}

// Function to find the median value in an array
double median_array(int *array, int size) {
    // Sort the array
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (array[i] > array[j]) {
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }

    // Calculate the median
    double median;
    if (size % 2 == 0) {
        median = (double) (array[size / 2] + array[size / 2 - 1]) / 2;
    } else {
        median = (double) array[size / 2];
    }
    return median;
}

// Function to print a histogram
void print_histogram(int *array, int size) {
    // Find the maximum value in the array
    int max = max_array(array, size);

    // Create a histogram
    int histogram[max + 1];
    for (int i = 0; i <= max; i++) {
        histogram[i] = 0;
    }
    for (int i = 0; i < size; i++) {
        histogram[array[i]]++;
    }

    // Print the histogram
    for (int i = 0; i <= max; i++) {
        printf("%d: ", i);
        for (int j = 0; j < histogram[i]; j++) {
            printf("*");
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Print a greeting
    print_greeting();

    // Print a message
    print_message("This is a message.");

    // Print an array
    int array[] = {1, 2, 3, 4, 5};
    print_array(array, 5);

    // Print the sum of an array
    int sum = sum_array(array, 5);
    printf("The sum of the array is %d.\n", sum);

    // Print the average of an array
    double average = average_array(array, 5);
    printf("The average of the array is %.2f.\n", average);

    // Print the maximum value in an array
    int max = max_array(array, 5);
    printf("The maximum value in the array is %d.\n", max);

    // Print the minimum value in an array
    int min = min_array(array, 5);
    printf("The minimum value in the array is %d.\n", min);

    // Print the median value in an array
    double median = median_array(array, 5);
    printf("The median value in the array is %.2f.\n", median);

    // Print a histogram
    print_histogram(array, 5);

    // Print a farewell
    print_farewell();

    return 0;
}