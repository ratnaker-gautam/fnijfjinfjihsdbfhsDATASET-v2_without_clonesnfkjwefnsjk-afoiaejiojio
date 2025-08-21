//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 50

// Function to generate random integers within a range
int random_int(int lower, int upper) {
    return (rand() % (upper - lower + 1)) + lower;
}

// Function to perform arithmetic operations
void perform_operations(int num1, int num2) {
    printf("\nArithmetic Operations for %d and %d:\n", num1, num2);
    printf("Addition: %d + %d = %d\n", num1, num2, num1 + num2);
    printf("Subtraction: %d - %d = %d\n", num1, num2, num1 - num2);
    printf("Multiplication: %d * %d = %d\n", num1, num2, num1 * num2);
    
    if (num2 != 0) {
        printf("Division: %d / %d = %.2f\n", num1, num2, (float)num1 / num2);
    } else {
        printf("Division: Division by zero is undefined.\n");
    }

    printf("Modulus: %d %% %d = %d\n", num1, num2, num1 % num2);
}

// Function to calculate the average of generated numbers
float calculate_average(int numbers[], int count) {
    int sum = 0;
    for (int i = 0; i < count; i++) {
        sum += numbers[i];
    }
    return (float)sum / count;
}

// Function to display numbers in a formatted way
void display_numbers(int numbers[], int count) {
    printf("\nGenerated Numbers:\n");
    for (int i = 0; i < count; i++) {
        printf("%d ", numbers[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

// Function to sort numbers using bubble sort
void bubble_sort(int numbers[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (numbers[j] > numbers[j + 1]) {
                // Swap numbers
                int temp = numbers[j];
                numbers[j] = numbers[j + 1];
                numbers[j + 1] = temp;
            }
        }
    }
}

// Main function
int main() {
    srand(time(0)); // Seed for random number generation

    int numbers[MAX_NUMBERS];
    
    // Generate random numbers
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = random_int(1, 100);
    }

    display_numbers(numbers, MAX_NUMBERS);

    // Sort the generated numbers
    bubble_sort(numbers, MAX_NUMBERS);
    printf("Sorted Numbers:\n");
    display_numbers(numbers, MAX_NUMBERS);

    // Calculate average
    float average = calculate_average(numbers, MAX_NUMBERS);
    printf("Average of generated numbers: %.2f\n", average);

    // Perform arithmetic operations on some random pairs
    for (int i = 0; i < 5; i++) {
        int num1 = random_int(1, 100);
        int num2 = random_int(0, 100); // Allowing num2 to be 0 for testing division
        perform_operations(num1, num2);
    }

    return 0;
}