//Code Llama-13B DATASET v1.0 Category: Prime Number Generator ; Style: puzzling
/*
 * Unique C Prime Number Generator Example Program
 *
 * This program generates prime numbers in a puzzling style.
 *
 * The program starts by defining a function to generate a random number
 * between 1 and 100. The function uses the rand() function to generate
 * a random number and then checks if it is a prime number. If it is,
 * the function returns the number. If not, it generates a new number and
 * checks it again.
 *
 * The main function then uses the function to generate prime numbers until
 * the user quits the program.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random prime number
int generate_prime(void) {
    int num;
    do {
        num = rand() % 100 + 1;
    } while (!is_prime(num));
    return num;
}

// Function to check if a number is prime
int is_prime(int num) {
    int i;
    for (i = 2; i <= num / 2; i++) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int prime;
    srand(time(NULL));
    while (1) {
        prime = generate_prime();
        printf("The next prime number is %d\n", prime);
        if (prime == 0) {
            break;
        }
    }
    return 0;
}