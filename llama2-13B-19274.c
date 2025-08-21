//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: modular
// Modular Arithmetic Madness

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOD 1000003

// Function to calculate the remainder of two numbers
int remainder(int a, int b) {
    return a % MOD;
}

// Function to calculate the greatest common divisor of two numbers
int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

// Function to calculate the Euclidean algorithm
int euclidean(int a, int b) {
    int r = remainder(a, b);
    int q = gcd(a, r);
    return q;
}

// Function to calculate the Bézout's identity
int bezout(int a, int b) {
    int r = remainder(a, b);
    int q = gcd(a, r);
    return q * r;
}

// Function to calculate the modular inverse of a number
int mod_inv(int a, int n) {
    int r = remainder(a, n);
    int q = gcd(a, n);
    return q * r;
}

int main() {
    int a, b, c, d;

    // Calculate the modular inverse of 17 modulo 23
    a = 17;
    b = 23;
    c = mod_inv(a, b);
    printf("17^(-1) mod 23 = %d\n", c);

    // Calculate the greatest common divisor of 12 and 18 modulo 23
    a = 12;
    b = 18;
    c = gcd(a, b);
    d = remainder(c, 23);
    printf("gcd(12, 18) mod 23 = %d\n", d);

    // Calculate the Bézout's identity of 24 and 31 modulo 23
    a = 24;
    b = 31;
    c = bezout(a, b);
    d = remainder(c, 23);
    printf("Bézout's identity(24, 31) mod 23 = %d\n", d);

    // Calculate the modular multiplicative inverse of 5 modulo 23
    a = 5;
    b = 23;
    c = mod_inv(a, b);
    d = c * a;
    printf("5^(-1) mod 23 = %d\n", d);

    return 0;
}