//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_DIGITS 10

int main() {
    int i, j, k, n, m, count = 0;
    int numbers[MAX_NUMBERS];
    int digits[MAX_DIGITS];
    int num_digits[MAX_NUMBERS];
    int sum = 0, product = 1;

    // Seed the random number generator
    srand(time(NULL));

    // Generate random numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 1000;
    }

    // Count the number of digits in each number
    for (i = 0; i < MAX_NUMBERS; i++) {
        n = numbers[i];
        m = 0;
        while (n > 0) {
            m++;
            n /= 10;
        }
        num_digits[i] = m;
    }

    // Sort the numbers based on their number of digits
    for (i = 0; i < MAX_NUMBERS - 1; i++) {
        for (j = i + 1; j < MAX_NUMBERS; j++) {
            if (num_digits[i] > num_digits[j]) {
                int temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
                int temp2 = num_digits[i];
                num_digits[i] = num_digits[j];
                num_digits[j] = temp2;
            }
        }
    }

    // Print the numbers in descending order
    printf("Numbers in descending order:\n");
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d (%d digits)\n", numbers[i], num_digits[i]);
    }

    // Calculate the sum and product of the numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        sum += numbers[i];
        product *= numbers[i];
    }

    // Print the sum and product
    printf("\nSum: %d\nProduct: %d\n", sum, product);

    return 0;
}