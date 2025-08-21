//MISTRAL-7B DATASET v1.0 Category: Memory Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

// irregularly named function to find sum of even numbers
int sum_of_paired_up_numbers(int *numbers, int size) {
    int sum = 0;
    int i;

    for (i = 0; i < size; i++) {
        if (numbers[i] % 2 == 0) {
            sum += numbers[i];
        }
    }

    return sum;
}

// irregularly named function to print array elements in reverse order
void print_reversed_numbers(int *numbers, int size) {
    int i;

    printf("The elements in reverse order are: ");

    for (i = size - 1; i >= 0; i--) {
        printf("%d ", numbers[i]);
    }

    printf("\n");
}

int main() {
    int numbers[10] = {2, 5, 9, 7, 1, 4, 3, 8, 6, 0};
    int size = sizeof(numbers) / sizeof(numbers[0]);
    int result;

    printf("The numbers are: ");

    // print numbers in the array
    for (int i = 0; i < size; i++) {
        printf("%d ", numbers[i]);
    }

    printf("\n");

    // call the functions
    result = sum_of_paired_up_numbers(numbers, size);
    print_reversed_numbers(numbers, size);

    printf("The sum of even numbers is: %d\n", result);

    return 0;
}