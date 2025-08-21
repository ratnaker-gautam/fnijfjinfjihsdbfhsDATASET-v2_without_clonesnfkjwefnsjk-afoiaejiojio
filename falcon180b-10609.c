//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 10000
#define MAX_DIGITS 6

int main() {
    int i, j, k, n, count, sum = 0;
    int numbers[MAX_NUMBERS], digits[MAX_NUMBERS];
    clock_t start, end;

    srand(time(NULL));

    // Generate random numbers
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 1000000;
    }

    // Calculate the number of digits for each number
    for (i = 0; i < MAX_NUMBERS; i++) {
        n = numbers[i];
        count = 0;
        while (n!= 0) {
            n /= 10;
            count++;
        }
        digits[i] = count;
    }

    // Sort the numbers based on the number of digits
    for (i = 0; i < MAX_NUMBERS - 1; i++) {
        for (j = i + 1; j < MAX_NUMBERS; j++) {
            if (digits[i] > digits[j]) {
                int temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
                temp = digits[i];
                digits[i] = digits[j];
                digits[j] = temp;
            }
        }
    }

    // Calculate the sum of the numbers with an even number of digits
    start = clock();
    for (i = 0; i < MAX_NUMBERS; i++) {
        if (digits[i] % 2 == 0) {
            sum += numbers[i];
        }
    }
    end = clock();

    // Print the result
    printf("The sum of the numbers with an even number of digits is: %d\n", sum);
    printf("Time taken: %.6fs\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}