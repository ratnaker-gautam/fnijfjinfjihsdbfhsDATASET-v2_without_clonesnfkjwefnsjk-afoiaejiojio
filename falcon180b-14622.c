//Falcon-180B DATASET v1.0 Category: Educational ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to check if a number is prime
int is_prime(int n) {
    if (n <= 1) {
        return 0;
    }
    for (int i = 2; i <= n / 2; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int num1, num2, sum = 0;
    srand(time(NULL));

    // Generate two random prime numbers
    do {
        num1 = rand_num(2, 100);
    } while (!is_prime(num1));

    do {
        num2 = rand_num(2, 100);
    } while (!is_prime(num2));

    printf("Two random prime numbers between 2 and 100:\n");
    printf("Number 1: %d\n", num1);
    printf("Number 2: %d\n", num2);

    // Calculate the sum of all even numbers between the two primes
    for (int i = num1; i <= num2; i++) {
        if (i % 2 == 0) {
            sum += i;
        }
    }

    printf("\nThe sum of all even numbers between %d and %d is: %d\n", num1, num2, sum);

    return 0;
}