//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

unsigned int bitwise_factorial(unsigned int n) {
    if (n == 0) {
        return 1;
    } else {
        return n & bitwise_factorial(n - 1);
    }
}

unsigned int bitwise_fibonacci(unsigned int n) {
    if (n <= 1) {
        return n;
    } else {
        return bitwise_fibonacci(n - 1) | bitwise_fibonacci(n - 2);
    }
}

unsigned int bitwise_gcd(unsigned int a, unsigned int b) {
    if (a == 0) {
        return b;
    } else if (b == 0) {
        return a;
    } else {
        return bitwise_gcd(b, a & b);
    }
}

unsigned int bitwise_lcm(unsigned int a, unsigned int b) {
    return (a * b) / bitwise_gcd(a, b);
}

unsigned int bitwise_isPrime(unsigned int n) {
    if (n <= 1) {
        return 0;
    } else if (n <= 3) {
        return 1;
    } else if (n % 2 == 0 || n % 3 == 0) {
        return 0;
    } else {
        unsigned int i = 5;
        while (i * i <= n) {
            if (n % i == 0 || n % (i + 2) == 0) {
                return 0;
            }
            i += 6;
        }
        return 1;
    }
}

void bitwise_printBinary(unsigned int n) {
    if (n == 0) {
        printf("0");
    } else {
        bitwise_printBinary(n >> 1);
        printf("%u", n & 1);
    }
}

int main() {
    printf("Bitwise factorial of 5: %u\n", bitwise_factorial(5));
    printf("Bitwise Fibonacci of 10: %u\n", bitwise_fibonacci(10));
    printf("Bitwise GCD of 12 and 18: %u\n", bitwise_gcd(12, 18));
    printf("Bitwise LCM of 12 and 18: %u\n", bitwise_lcm(12, 18));
    printf("Is 13 prime? %s\n", bitwise_isPrime(13) ? "Yes" : "No");
    printf("Binary representation of 13: ");
    bitwise_printBinary(13);
    printf("\n");
    return 0;
}