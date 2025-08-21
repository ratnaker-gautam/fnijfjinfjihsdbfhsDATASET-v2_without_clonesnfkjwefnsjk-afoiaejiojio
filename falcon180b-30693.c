//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>

#define MAX_FIBONACCI_NUMBERS 1000000
#define MAX_FIBONACCI_NUMBER_DIGITS 1000

struct fibonacci_number {
    int value;
    int digits;
};

struct fibonacci_number fibonacci_numbers[MAX_FIBONACCI_NUMBERS];
int num_fibonacci_numbers = 0;

void generate_fibonacci_numbers() {
    int i, j, k, l;
    struct fibonacci_number *fibonacci_number;
    fibonacci_numbers[num_fibonacci_numbers].value = 0;
    fibonacci_numbers[num_fibonacci_numbers].digits = 1;
    num_fibonacci_numbers++;
    fibonacci_numbers[num_fibonacci_numbers].value = 1;
    fibonacci_numbers[num_fibonacci_numbers].digits = 1;
    num_fibonacci_numbers++;
    for (i = 2; i < MAX_FIBONACCI_NUMBERS; i++) {
        fibonacci_number = &fibonacci_numbers[i];
        fibonacci_number->value = fibonacci_numbers[i - 1].value + fibonacci_numbers[i - 2].value;
        fibonacci_number->digits = fibonacci_numbers[i - 1].digits + 1;
        if (fibonacci_number->digits > MAX_FIBONACCI_NUMBER_DIGITS) {
            printf("Error: Maximum Fibonacci number digits (%d) exceeded.\n", MAX_FIBONACCI_NUMBER_DIGITS);
            exit(1);
        }
        num_fibonacci_numbers++;
    }
}

void print_fibonacci_numbers() {
    int i;
    for (i = 0; i < num_fibonacci_numbers; i++) {
        printf("%d (%d digits)\n", fibonacci_numbers[i].value, fibonacci_numbers[i].digits);
    }
}

int main() {
    srand(time(NULL));
    generate_fibonacci_numbers();
    print_fibonacci_numbers();
    return 0;
}