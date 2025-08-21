//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_OPERATIONS 10

typedef struct {
    double *values;
    int size;
} NumberArray;

void initialize_array(NumberArray *arr, int size) {
    arr->size = size;
    arr->values = (double *)malloc(size * sizeof(double));
    if (arr->values == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
    for (int i = 0; i < size; i++) {
        arr->values[i] = (double)(rand() % 100);
    }
}

void free_array(NumberArray *arr) {
    free(arr->values);
    arr->size = 0;
}

double sum(const NumberArray *arr) {
    double total = 0.0;
    for (int i = 0; i < arr->size; i++) {
        total += arr->values[i];
    }
    return total;
}

double average(const NumberArray *arr) {
    return (arr->size > 0) ? (sum(arr) / arr->size) : 0.0;
}

double variance(const NumberArray *arr) {
    double avg = average(arr);
    double var = 0.0;
    for (int i = 0; i < arr->size; i++) {
        var += (arr->values[i] - avg) * (arr->values[i] - avg);
    }
    return (arr->size > 1) ? (var / (arr->size - 1)) : 0.0;
}

double standard_deviation(const NumberArray *arr) {
    return sqrt(variance(arr));
}

void print_statistics(const NumberArray *arr) {
    printf("Statistics:\n");
    printf("Sum: %.2f\n", sum(arr));
    printf("Average: %.2f\n", average(arr));
    printf("Variance: %.2f\n", variance(arr));
    printf("Standard Deviation: %.2f\n", standard_deviation(arr));
}

void perform_operations(const NumberArray *arr) {
    int operation_counter = 0;
    while (operation_counter < MAX_OPERATIONS) {
        int op = rand() % 3;
        double val1 = arr->values[rand() % arr->size];
        double val2 = arr->values[rand() % arr->size];
        
        switch(op) {
            case 0: // Addition
                printf("Operation %d: %.2f + %.2f = %.2f\n", operation_counter+1, val1, val2, val1 + val2);
                break;
            case 1: // Subtraction
                printf("Operation %d: %.2f - %.2f = %.2f\n", operation_counter+1, val1, val2, val1 - val2);
                break;
            case 2: // Multiplication
                printf("Operation %d: %.2f * %.2f = %.2f\n", operation_counter+1, val1, val2, val1 * val2);
                break;
        }
        operation_counter++;
    }
}

void display_array(const NumberArray *arr) {
    printf("Array Values:\n");
    for (int i = 0; i < arr->size; i++) {
        printf("%.2f ", arr->values[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    NumberArray numberArray;

    initialize_array(&numberArray, MAX_NUMBERS);
    display_array(&numberArray);
    
    print_statistics(&numberArray);
    perform_operations(&numberArray);
    
    free_array(&numberArray);
    return 0;
}