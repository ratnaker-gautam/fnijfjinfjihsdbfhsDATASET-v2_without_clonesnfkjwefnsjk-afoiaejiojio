//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000
#define MAX_DIGITS 10

int main() {
    int num_numbers, i, j, k, carry, sum;
    int numbers[MAX_NUMBERS];
    char number_str[MAX_NUMBERS][MAX_DIGITS + 1];

    srand(time(NULL));

    // Generate random numbers
    num_numbers = rand() % MAX_NUMBERS + 1;
    for (i = 0; i < num_numbers; i++) {
        numbers[i] = rand() % 1000 + 1;
        sprintf(number_str[i], "%d", numbers[i]);
    }

    // Print the numbers
    for (i = 0; i < num_numbers; i++) {
        printf("%s ", number_str[i]);
    }
    printf("\n");

    // Add the numbers
    for (i = 0; i < num_numbers; i++) {
        for (j = i + 1; j < num_numbers; j++) {
            sum = 0;
            carry = 0;
            for (k = 0; k < MAX_DIGITS; k++) {
                sum += carry;
                sum += numbers[i] % 10 + numbers[j] % 10;
                carry = sum / 10;
                numbers[i] = numbers[i] / 10;
                numbers[i] += carry;
                numbers[j] = numbers[j] / 10;
            }
        }
    }

    // Print the sum
    printf("The sum is: ");
    for (i = 0; i < num_numbers; i++) {
        printf("%d", numbers[i]);
    }
    printf("\n");

    return 0;
}