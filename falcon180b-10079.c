//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random integer between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to calculate the greatest common divisor using Euclid's algorithm
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    } else {
        return gcd(b, a % b);
    }
}

// Function to calculate the least common multiple using prime factorization
int lcm(int a, int b) {
    int max_num = (a > b)? a : b;
    int result = 1;
    for (int i = 2; i <= max_num; i++) {
        while (max_num % i == 0) {
            max_num /= i;
        }
    }
    for (int i = max_num; i > 1; i--) {
        while (max_num % i == 0) {
            result *= i;
            max_num /= i;
        }
    }
    return result;
}

int main() {
    srand(time(NULL));
    int num1, num2;

    // Generate two random integers between 1 and 1000
    num1 = rand_int(1, 1000);
    num2 = rand_int(1, 1000);

    printf("Random integers:\n");
    printf("num1 = %d\n", num1);
    printf("num2 = %d\n", num2);

    // Calculate the greatest common divisor and least common multiple of num1 and num2
    int gcd_result = gcd(num1, num2);
    int lcm_result = lcm(num1, num2);

    printf("\nResults:\n");
    printf("GCD(num1, num2) = %d\n", gcd_result);
    printf("LCM(num1, num2) = %d\n", lcm_result);

    return 0;
}